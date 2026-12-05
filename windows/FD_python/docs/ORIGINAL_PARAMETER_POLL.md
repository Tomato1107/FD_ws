# Original FD partial parameter reads

The retained REA/IDA pseudocode for `0x40e130` attempts all available regions and renders the persistent region buffers if any principal region succeeds. Region range extraction is in `0x409290`; rendering is in `0x40b010` (SC/PWM) and `0x40b4f0` (Modbus).

| Protocol | Read order | Successful-display gate |
|---|---|---|
| SC/PWM | EPROM1, SRAM1, EPROM, SRAM, DEFAULT | Any of the first four available regions; DEFAULT's return is ignored at `0x40e412` |
| Modbus | INFO, EPROM, SRAM, RONLY, DEFAULT | Any available region |

`parameters.read_poll` returns `PollResult(values, any_success, failures)` in both implementations. Rust returns `Result<PollResult, String>`. `values` contains pairs `(address, value)` only for complete successful regions. `failures` contains `(region, error)` pairs. Invalid configuration or decode errors are returned/raised. Reads continue after transport failure. Unknown custom region names are rejected because original code has no corresponding read slot.

Worker code merges successful values into the selected device's retained table, including DEFAULT values from a poll whose display gate is false. A later successful poll publishes the merged table. All principal failures emit Timeout without discarding selection or old table values. Modbus status comes from the merged RONLY status value; SC/PWM packet status remains the last successfully parsed status because the protocol code updates it only after a valid frame. The existing strict `read_all` remains available for explicit reads and write verification.

Failed regions on the first poll remain absent, because this investigation did not establish original first-use buffer initialization. A failed multi-chunk region might partially overwrite original memory before failure; this boundary is also unverified. The implementation retains only complete successful region values rather than inventing an unobserved partial-buffer contract.

Focused Python data, cache and poll tests: 34 passed. Focused Rust parameter tests: 9 passed. These are simulated transport/function tests plus static reference evidence, not physical UART acceptance.
