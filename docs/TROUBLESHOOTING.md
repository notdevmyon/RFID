# Troubleshooting Log

Record reproducible problems here. Include the exact error text, board model, code version and what was tested.

## Open issues

### Previous unfinished firmware was not in GitHub

- **Status:** Repository inspection found no earlier firmware source.
- **Action taken:** A new starter firmware and diagnostic sketches have been added under `firmware/esp8266/`.
- **Next action:** If the teammate has the earlier sketch, ask them to forward/upload it before replacing their copy. Compare it with the new baseline rather than discarding useful work.

### New firmware has not been compiled on the target toolchain

- **Status:** NOT VERIFIED.
- **Reason:** Arduino IDE and ESP8266 board package are not installed in the current workflow, and no physical board is available here.
- **Next action:** Compile the serial test first at school. Record the exact IDE error if compilation fails.

### Physical pinout is not confirmed

- **Status:** NOT VERIFIED.
- **Reason:** Exact ESP8266 board model and module markings have not been provided.
- **Next action:** Confirm board model and pin labels before wiring. The committed pin map is only a NodeMCU-style default.

### Apps Script has not been deployed

- **Status:** NOT TESTED.
- **Next action:** Follow `backend/apps-script/README.md`, create Script Properties, run setupProjectSheets and deploy the Web App.

## Test entry template

### YYYY-MM-DD — Short issue title

- Board/module:
- Firmware/backend version:
- Expected result:
- Actual result:
- Exact error/log:
- Steps already tried:
- Root cause:
- Fix:
- Verification result:
