"""Original group-test membership and per-read rate estimates."""
from dataclasses import dataclass
import time
from .protocol import Protocol


@dataclass
class Stats:
    id: int = 0
    successes: int = 0
    failures: int = 0
    last_us: int = 0
    average_us: float = 0.0
    kbps: float = 0.0

    def record(self, device_id, success, elapsed_us, configured_count):
        self.id,self.last_us = device_id,elapsed_us
        if success:
            self.successes = min((1<<64)-1,self.successes+1)
        else:
            self.failures = min((1<<64)-1,self.failures+1)
        attempts = self.successes + self.failures
        self.average_us += (elapsed_us-self.average_us)/attempts
        self.kbps = (8000000*(configured_count+14)//max(elapsed_us,1))/1000 if success else 0.0


def compatible(selected, candidate):
    return all(selected.identity[i] == candidate.identity[i] for i in [0,3,2])


def read_plan(protocol, selected):
    configured = selected.debug.feedback_end-selected.debug.feedback_start+1
    if not 1 <= configured <= 65535:
        raise ValueError('Invalid communication-test feedback range')
    return (256,10,configured) if protocol == Protocol.MODBUS else (selected.debug.feedback_start,configured,configured)


def test_step(bus, selected, device, stats):
    if not compatible(selected,device):
        raise ValueError('Device does not belong to the selected communication-test group')
    address,count,configured = read_plan(bus.protocol,selected)
    start = time.perf_counter_ns()
    success = False
    try:
        bus.read(device.id,address,count)
        success = True
    finally:
        stats.record(device.id,success,(time.perf_counter_ns()-start)//1000,configured)


def probe(bus, device, stats):
    test_step(bus,device,device,stats)
