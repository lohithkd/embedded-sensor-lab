# VoltTwin AI | Battery Health Digital Twin

AI-assisted original reference implementation for a single-cell Li-ion telemetry research project. **Not hardware validated, not a certified BMS, and no measured performance is claimed.** This is a new implementation, not a copy of the owner's existing local project.

## Architecture
```mermaid
flowchart LR
 A[Voltage divider] --> D[ESP32 ADC]
 B[ACS712 conditioned output] --> D
 C[DHT11 ambient temperature] --> E[ESP32 firmware]
 D --> E
 E -->|HTTP JSON| F[Flask API]
 F --> G[(SQLite)]
 G --> H[SOC and anomaly analysis]
 H --> I[Live dashboard]
```
## Run a synthetic demonstration
Python 3.10+:
```powershell
python -m venv .venv
.venv\Scripts\Activate.ps1
pip install -r requirements.txt
$env:VOLT_KEY="local-demo-key"
$env:VOLT_DB="simulation.db"
python app.py
```
In another terminal set the same key and run python simulate.py. Open http://127.0.0.1:5000. Run python -m unittest test_battery for expected behavior checks. Tests have not been executed in this upload.

## Hardware integration
ESP32 GPIO34: calibrated voltage divider output. GPIO35: ACS712 output through a suitable level divider (example 10k series and 20k to ground gives 2/3 ratio). GPIO4: DHT11 data with suitable pull-up to 3.3V. Common ground for low-voltage sensor circuits. ACS712 requires appropriate 5V supply; never feed its raw output to ESP32. Verify ADC input limits and calibrate zero offset, divider and sensitivity using a meter before connecting. DHT11 measures ambient air, not cell surface temperature. Use a protected cell and appropriate charger; this software must not control charging or substitute for hardware protection.

For local hardware testing configure credentials in firmware locally (never commit real secrets), set VOLT_KEY and launch flask --app app run --host 0.0.0.0 on a trusted isolated LAN. HTTP is plaintext; production requires TLS, authentication and access controls. Do not expose this development server publicly.

## Analytics
SOC uses illustrative open-circuit voltage interpolation, unreliable under load. Power is V times I. Isolation Forest uses manually approved baseline records only (at least 30); until then the dashboard explicitly reports no model. To approve a known-good baseline, inspect readings in SQLite and set baseline=1 only for verified normal record IDs. Do not mix simulated and real measurements. Model retraining per request is suitable only for small demonstrations.

## Validation plan
Compare voltage and current against calibrated instruments, measure ADC repeatability, evaluate temperature against a reference, test missing Wi-Fi and malformed packets, and assess anomaly false positives on held-out labeled data. Record actual results before claiming accuracy. No state-of-health or remaining-life prediction is implemented.

## Roadmap
Persistent model training, authenticated baseline management, time-series evaluation, calibrated coulomb counting, and hardware-in-loop testing.
