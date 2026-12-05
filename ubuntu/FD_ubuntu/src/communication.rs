//! Firmware-page group communication test: FD.exe 0x410D60, 0x410B90, 0x410C80.
use crate::{
    device::Device,
    protocol::{Bus, Protocol},
};
use std::time::Instant;

#[derive(Clone, Debug, Default)]
pub struct Stats {
    pub id: u8,
    pub successes: u64,
    /// All unsuccessful reads, including timeouts and invalid responses.
    pub failures: u64,
    pub last_us: u128,
    /// Mean elapsed time of all attempted reads, including failed reads.
    pub average_us: f64,
    /// Original per-read estimate in decimal kbit/s; not measured wire utilization.
    pub kbps: f64,
}

impl Stats {
    fn record(&mut self, id: u8, success: bool, elapsed_us: u128, configured_count: u16) {
        self.id = id;
        self.last_us = elapsed_us;
        if success {
            self.successes = self.successes.saturating_add(1);
        } else {
            self.failures = self.failures.saturating_add(1);
        }
        let attempts = self.successes as f64 + self.failures as f64;
        self.average_us += (elapsed_us as f64 - self.average_us) / attempts;
        // 0x410B90 truncates to whole bit/s before converting to kbit/s.
        // Guard zero-microsecond reads instead of reproducing division by zero.
        self.kbps = if success {
            (8_000_000u128 * (u128::from(configured_count) + 14) / elapsed_us.max(1)) as f64
                / 1000.0
        } else {
            0.0
        };
    }
}

/// 0x410D60 ignores firmware/model minor versions when selecting the group.
pub fn compatible(selected: &Device, candidate: &Device) -> bool {
    selected.identity[0] == candidate.identity[0]
        && selected.identity[3] == candidate.identity[3]
        && selected.identity[2] == candidate.identity[2]
}

fn read_plan(protocol: Protocol, selected: &Device) -> Result<(u16, u16, u16), String> {
    let configured_count = selected
        .debug
        .feedback_end
        .checked_sub(selected.debug.feedback_start)
        .and_then(|span| span.checked_add(1))
        .ok_or("Invalid communication-test feedback range")?;
    let (address, count) = if protocol == Protocol::Modbus {
        (256, 10)
    } else {
        (selected.debug.feedback_start, configured_count)
    };
    Ok((address, count, configured_count))
}

/// Read one compatible group member using the selected device's configuration.
/// Errors update this device's statistics; the scheduler must continue with the next member.
/// The caller selects bus.protocol and owns cancellation, group iteration and UI updates.
pub fn test_step(
    bus: &mut Bus,
    selected: &Device,
    device: &Device,
    stats: &mut Stats,
) -> Result<(), String> {
    if !compatible(selected, device) {
        return Err("Device does not belong to the selected communication-test group".into());
    }
    let (address, count, configured_count) = read_plan(bus.protocol, selected)?;
    let started = Instant::now();
    let result = bus.read(device.id, address, count).map(|_| ());
    stats.record(
        device.id,
        result.is_ok(),
        started.elapsed().as_micros(),
        configured_count,
    );
    result
}

/// Probe a single device using its own feedback range.
pub fn probe(bus: &mut Bus, device: &Device, stats: &mut Stats) -> Result<(), String> {
    test_step(bus, device, device, stats)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn original_rate_truncation_and_cumulative_failure_count() {
        let mut stats = Stats::default();
        stats.record(7, true, 333, 17);
        assert_eq!(stats.id, 7);
        assert_eq!((stats.successes, stats.failures), (1, 0));
        assert_eq!(stats.kbps, 744.744);
        stats.record(7, false, 25_000, 17);
        assert_eq!((stats.successes, stats.failures), (1, 1));
        assert_eq!(stats.kbps, 0.0);
        assert_eq!(stats.average_us, 12_666.5);
        stats.record(7, true, 500, 17);
        assert_eq!((stats.successes, stats.failures), (2, 1));
        assert_eq!(stats.last_us, 500);
        assert!((stats.average_us - 8_611.0).abs() < 0.000_001);
        assert_eq!(stats.kbps, 496.0);
    }

    #[test]
    fn zero_timer_resolution_does_not_panic_or_make_infinite_rate() {
        let mut stats = Stats::default();
        stats.record(1, true, 0, 10);
        assert_eq!(stats.last_us, 0);
        assert_eq!(stats.average_us, 0.0);
        assert_eq!(stats.kbps, 192_000.0);
        stats.record(1, false, 0, 10);
        assert_eq!(stats.kbps, 0.0);
        assert!(stats.average_us.is_finite());
    }
}
