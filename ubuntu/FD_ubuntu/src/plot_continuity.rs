//! Leave a gap at single-turn position discontinuities; preserve raw samples/CSV.
pub fn connect(channel: usize, previous: f64, current: f64) -> bool {
    previous.is_finite()
        && current.is_finite()
        && !(channel <= 1
            && (0.0..=4095.0).contains(&previous)
            && (0.0..=4095.0).contains(&current)
            && (previous - current).abs() > 2048.0)
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn wrap_gaps_preserve_normal_motion_other_channels_and_multiturn() {
        for channel in [0, 1] {
            assert!(!connect(channel, 4095., 0.));
            assert!(!connect(channel, 0., 4095.));
            assert!(connect(channel, 2048., 2050.));
            assert!(connect(channel, 4100., 10.));
            assert!(connect(channel, -10., 4090.));
        }
        assert!(connect(2, 4095., 0.));
        assert!(!connect(0, f64::NAN, 10.));
        assert!(!connect(3, 10., f64::INFINITY));
    }
}
