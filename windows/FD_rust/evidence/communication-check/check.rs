//! Isolated scheduler-contract tests. No UART, HTTP, or original GUI execution.
mod device {
    #[derive(Clone)]
    pub struct DebugProfile {
        pub feedback_start: u16,
        pub feedback_end: u16,
    }
    #[derive(Clone)]
    pub struct Device {
        pub id: u8,
        pub identity: [u8; 5],
        pub debug: DebugProfile,
    }
}
mod protocol {
    #[derive(Clone, Copy, PartialEq, Eq)]
    pub enum Protocol {
        ScServo,
        Pwm,
        Modbus,
    }
    pub struct Bus {
        pub protocol: Protocol,
        pub reads: Vec<(u8, u16, u16)>,
        pub fail_id: Option<u8>,
    }
    impl Bus {
        pub fn read(&mut self, id: u8, address: u16, count: u16) -> Result<Vec<u8>, String> {
            self.reads.push((id, address, count));
            if self.fail_id == Some(id) {
                Err("scripted timeout".into())
            } else {
                Ok(vec![0; count as usize])
            }
        }
    }
}
#[path = "../../src/communication.rs"]
mod communication;
use device::{DebugProfile, Device};
use protocol::{Bus, Protocol};
fn device(id: u8) -> Device {
    Device {
        id,
        identity: [3, 20, 0, 9, 3],
        debug: DebugProfile {
            feedback_start: 56,
            feedback_end: 72,
        },
    }
}
#[test]
fn selected_group_range_and_minor_versions() {
    let selected = device(1);
    let mut candidate = device(2);
    candidate.identity[1] = 99;
    candidate.identity[4] = 5;
    candidate.debug.feedback_start = 10;
    candidate.debug.feedback_end = 12;
    assert!(communication::compatible(&selected, &candidate));
    for protocol in [Protocol::ScServo, Protocol::Pwm] {
        let mut bus = Bus {
            protocol,
            reads: vec![],
            fail_id: None,
        };
        let mut stats = communication::Stats::default();
        communication::test_step(&mut bus, &selected, &candidate, &mut stats).unwrap();
        assert_eq!(bus.reads, [(2, 56, 17)]);
        assert_eq!(stats.successes, 1);
    }
    for index in [0, 2, 3] {
        let mut different = candidate.clone();
        different.identity[index] += 1;
        assert!(!communication::compatible(&selected, &different));
    }
}
#[test]
fn modbus_fixed_range_and_timeout_does_not_block_next_member() {
    let selected = device(1);
    let candidate = device(2);
    let mut bus = Bus {
        protocol: Protocol::Modbus,
        reads: vec![],
        fail_id: Some(1),
    };
    let mut failed = communication::Stats::default();
    let mut good = communication::Stats::default();
    assert!(communication::test_step(&mut bus, &selected, &selected, &mut failed).is_err());
    communication::test_step(&mut bus, &selected, &candidate, &mut good).unwrap();
    assert_eq!(bus.reads, [(1, 256, 10), (2, 256, 10)]);
    assert_eq!(
        (failed.failures, failed.successes, failed.kbps),
        (1, 0, 0.0)
    );
    assert_eq!((good.failures, good.successes), (0, 1));
}
#[test]
fn invalid_group_or_range_never_reads_and_single_probe_uses_own_range() {
    let selected = device(1);
    let mut candidate = device(2);
    candidate.identity[0] = 10;
    let mut bus = Bus {
        protocol: Protocol::ScServo,
        reads: vec![],
        fail_id: None,
    };
    let mut stats = communication::Stats::default();
    assert!(communication::test_step(&mut bus, &selected, &candidate, &mut stats).is_err());
    assert!(bus.reads.is_empty());
    candidate.debug.feedback_start = 72;
    candidate.debug.feedback_end = 56;
    assert!(communication::probe(&mut bus, &candidate, &mut stats).is_err());
    assert!(bus.reads.is_empty());
    candidate.debug.feedback_start = 10;
    candidate.debug.feedback_end = 12;
    communication::probe(&mut bus, &candidate, &mut stats).unwrap();
    assert_eq!(bus.reads, [(2, 10, 3)]);
}
