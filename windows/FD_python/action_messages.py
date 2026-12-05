"""Original message text; sources are in evidence/original-action-messages.json."""
import json
from pathlib import Path

MESSAGES = json.loads((Path(__file__).parent/'assets/action_messages.json').read_text(encoding='utf-8'))
ACTIONS = {'write':'parameter_write', 'import':'parameter_import', 'restore':'restore',
           'calibrate':'calibration', 'backup':'backup', 'upload':'firmware_upgrade'}

def message(key, english, *values):
    item = MESSAGES[key]
    body, title = item['en' if english else 'zh']
    return (body % values if values else body), title, item['flags']

def outcome(action, ok, english, detail=''):
    if action not in ACTIONS or action == 'upload' and ok:
        return None
    if action == 'write' and not ok and (detail=='FD_DUPLICATE_ID' or detail.startswith('FD_DUPLICATE_ID:')):
        return message('parameter_write_duplicate_id',english)
    if action == 'import' and not ok and detail.startswith('FD_PARAMETER_MISMATCH:'):
        body,title,flags = message('parameter_import_mismatch',english)
        detail=detail.partition(':')[2].strip()
    else:
        body,title,flags = message(ACTIONS[action]+('_success' if ok else '_failure'),english)
    # Preserve recovery diagnostics when a failed operation may have partly changed a device.
    if not ok and detail:
        body += '\r\n\r\n' + detail
    return body,title,flags
