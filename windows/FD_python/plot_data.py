"""Display gaps at single-turn position jumps; never alter raw samples or CSV."""
import math


def connect(channel, previous, current):
    return (math.isfinite(previous) and math.isfinite(current)
            and not (channel <= 1 and 0 <= previous <= 4095 and 0 <= current <= 4095
                     and abs(previous - current) > 2048))
