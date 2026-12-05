# Original FD configuration cache comparison

Target: `FD1985-250729/FD.exe`, SHA-256 `8518f15ba9e2499996f4ba4571452c4cac465257a866e6a72edee5af7b28209a`.
Evidence: REA retained IDA pseudocode in `FD_rust/evidence/application-code/functions/`. Pseudocode is a reconstruction of the analyzed database, not original source. This comparison is static; it does not establish live server behavior or hardware acceptance.

| Behavior | Original evidence | Rust and Python implementation |
|---|---|---|
| Cache folder | `0x417500`, GetTempPathA at `0x417581`, assigned to prefixes at `0x4175ec..0x417613` | GetTempPathW root; no FD_rust/FD_python subfolder |
| Requested names | `0x416f20`, resources 180/179/210 | setup.log, setup_modbus.log, setup_pwm.log; English adds `_en` before `.log` |
| Date storage | `0x4167d0`, `0x416fc0` | HKCU Software\FD; REG_SZ value name is the requested filename; value is exact createdDate text |
| Check order | `0x417500`, branches at `0x4177c7..0x417887` | Modbus, PWM, SC |
| Cache decision | `0x416fc0` | Missing/unreadable cache or missing/different registry date requires download; null data keeps an existing readable cache; matching date needs no file payload |
| Requests | `0x417500`, calls at `0x4178a5` and `0x417991` | One GET for the check, another GET only when replacement is required; an empty first response fails that protocol without retry |
| Saved name | `0x417500`, filename extraction `0x417aa7`, path `0x417af3`, write `0x417b44` | Returned filename, validated as a safe basename, inside the cache directory |
| Date write outcome | `0x417b9f`, return ignored | Catalog remains successful if registry date write fails; a diagnostic is reported |
| Overall success | `0x417bd1`, failures < 3 | At least one successful check returns success; details still report failed protocols |
| Ctrl+N | `0x4079b0`, `0x407c22..0x407c48` | Current working directory, original names |
| Ctrl+M | `0x4079b0`, `0x407d10`, `0x407d63`, `0x407db6`; `0x406280` | Copy SC, PWM, Modbus current-directory files into cache; do not change registry dates |

The previous implementation used LOCALAPPDATA/FD_rust/catalogs or LOCALAPPDATA/FD_python/catalogs and `.date` sidecars. Those locations are no longer read or written by config_store. No old user files were migrated or deleted during this change.

## Deliberate safety and offline differences

The rebuild validates every downloaded catalog before replacement, restricts names to basenames, caps decoded files at 51,200 bytes, creates a `.previous` backup, and uses atomic replacement. Original code writes directly from a fixed 51,200-byte buffer; the code does not reproduce its possible malformed-input overflow or path traversal. Ctrl+M validates all three input files before writing any. The original sequential copies could leave a partially imported group.

When a cache file is absent, the existing rebuild still loads its bundled original table. `0x417d90` contains no equivalent fallback: its open failure returns 0. This is an explicit offline extension, not a claim of exact original failure behavior. Existing invalid cache content still reports an error instead of silently loading the bundled table.

Dates remain text for cache comparisons. For example, `000123` differs from `123`; catalog dates are not forced through the firmware timestamp integer parser. Missing or null dates map to the original parser's empty text.

The applications now share the original cache and date values. Running an online update or Ctrl+M can therefore change files that original FD later loads. The test suite uses separate temporary directories and injected date access; tests did not write those user cache files or HKCU values.

## Verification

Python cache tests: 8 passed. Rust cache tests: 7 passed. Cases include the request sequence, metadata-only date match, nested JSON data, null responses, exact date text, server filename, partial and total failure, invalid catalog/path rejection, old-file backup, registry write failure, import order and GetTempPathW root. Rust Windows registry code compiled. Registry writes and live HTTP responses were not exercised against the user's actual configuration.
