# 🏦 MFS_S01_RegisterMarchant — LoadRunner VuGen Script

A LoadRunner VuGen performance test script that simulates an end-to-end **Merchant Registration** workflow on the **MFS Admin Portal** (Mobile Financial Services), built using the Web HTTP/HTML protocol.

---

## 🎯 Project Overview

This script demonstrates:

- OAuth 2.0 Bearer Token authentication via Password Grant flow
- Dynamic correlation of access tokens and auto-generated reference numbers
- Conditional security question handling using `strcmp` at runtime
- Data-driven testing with 4 external `.dat` parameter files
- Dynamic merchant name generation using `lr_param_sprintf` with 5 random letter draws
- Runtime-generated random bank account number, contact number, and registration date
- Transaction-based performance measurement across 7 steps
- Web HTTP/HTML protocol scripting in VuGen with REST API targets

---

## 📁 Project Structure

```
MFS_S01_RegisterMarchant/
├── RegisterMerchant.c                       # Main action script — all transactions, correlations, and logic
├── vuser_init.c                             # Virtual user initialisation (empty)
├── vuser_end.c                              # Virtual user teardown (empty)
├── globals.h                                # Global variables (thinktime, stranswer)
├── MFS_S01_RegisterMarchant.prm             # Parameter definitions and configuration
├── MFS_S01_RegisterMarchant.usr             # Script metadata (protocol, version, actions)
├── default.cfg                              # Runtime settings (iterations, logging, think time)
├── default.usp                              # Run logic profile
├── p_URL.dat                                # Application base URL
├── p_username.dat                           # Admin credentials (2 columns)
├── p_locality.dat                           # Merchant locality values
├── p_randomLetter.dat                       # Letter pool for dynamic merchant name generation
├── WebSocketBuffer.h                        # WebSocket buffer header
└── data/                                    # Recording snapshots, request/response headers, JSON bodies
```

---

## 🚀 Quick Start

### Prerequisites

- LoadRunner Professional / VuGen 2022 or later
- Network access to the MFS Admin Portal (default: `http://124.123.109.112:8701/`)
- Valid admin credentials pre-configured in `p_username.dat`

### Run the Script

```bash
# 1. Open VuGen and load the script
File → Open Script → Select MFS_S01_RegisterMarchant.usr

# 2. Verify the MFS Admin Portal is accessible
Open http://124.123.109.112:8701/ in a browser

# 3. Update credentials if needed
Edit p_username.dat with valid admin username and password

# 4. Update target URL (if using a different environment)
Edit p_URL.dat with the correct base URL

# 5. Compile the script
Press Ctrl+F5 to compile and verify no errors

# 6. Run the script
Press F5 to replay
```

### Access Points

| Service | URL |
|---------|-----|
| MFS Admin Portal | `http://124.123.109.112:8701/` |
| OAuth Token Endpoint | `{p_URL}oauth/token` |
| Security Question | `{p_URL}adminPortal/secQue` |
| Security Validation | `{p_URL}adminPortal/secVal` |
| Generate Reference | `{p_URL}adminPortal/genReference` |
| Register Merchant | `{p_URL}adminPortal/registerMerchant` |
| Merchant Validation | `{p_URL}adminPortal/merchantVal/{c_referenceNumber}` |

---

## 🛠️ Tech Stack

**Performance Testing**
- LoadRunner VuGen 2022 — Script recording and replay
- Web HTTP/HTML Protocol — HTTP/1.1 request simulation

**Target Application**
- MFS Admin Portal — Angular-based frontend
- REST API backend — JSON over HTTP
- OAuth 2.0 — Bearer token authentication (Password Grant flow)

---

## 📊 Business Flow

The script replicates a complete admin user journey through **7 transactions**:

| Step | Transaction | Description |
|------|-------------|-------------|
| 1 | `MFS_S01_RegisterMerchant_T01_Launch` | Opens the MFS Admin Portal landing page |
| 2 | `MFS_S01_RegisterMerchant_T02_Login` | Authenticates via OAuth 2.0 and retrieves the security question |
| 3 | `MFS_S01_RegisterMerchant_T03_SecurityQuestion` | Evaluates and submits the answer to the security question |
| 4 | `MFS_S01_RegisterMerchant_T04_Navigate_Merchants_Tab` | Navigates to the Merchants tab and loads all reference data |
| 5 | `MFS_S01_RegisterMerchant_T05_Save_Merchant` | Generates a unique merchant reference number |
| 6 | `MFS_S01_RegisterMerchant_T06_Click_Process` | Submits the merchant registration form and performs merchant validation |
| 7 | `MFS_S01_RegisterMerchant_T07_Logout` | Ends the user session (client-side only — no server request) |

---

## 📚 Features

### ✅ Implemented

- End-to-end merchant registration workflow (7 transactions)
- OAuth 2.0 Password Grant authentication with Bearer token injected globally via `web_add_auto_header`
- 5 correlated dynamic parameters using `web_reg_save_param_ex`
- Conditional security question logic using `strcmp` to map question text to the correct answer at runtime
- Dynamic 5-character merchant name generation using `lr_param_sprintf` with 5 independent random letter draws
- Merchant validation via multipart/form-data POST with `c_token` and file fields
- Data-driven parameterisation with 4 external `.dat` files
- Runtime-generated random bank account number, contact number, and registration date per iteration
- Transaction naming convention: `ScenarioID_ScenarioName_TransactionNumber_ActionDescription`

### 🚧 Planned

- Content checks (`web_reg_find`) per transaction for response validation
- Additional MFS scenarios (e.g. Edit Merchant, Deactivate Merchant, Search Merchant)
- Multi-user load scenario configuration in Controller
- Expanded `p_username.dat` with additional admin accounts for concurrent load runs

---

## 🔗 Correlation

The script handles the following dynamic values using `web_reg_save_param_ex`:

| Correlated Parameter | Source | Boundary (LB / RB) | Purpose |
|---------------------|--------|--------------------|---------|
| `c_authToken` | OAuth token response | `LB=access_token":"` / `RB=","token_type` | Bearer token — injected as `Authorization` header for all subsequent API calls |
| `c_question` | Security question response | `LB=question":"` / `RB=","` | Question text — evaluated in `strcmp` conditional to determine the correct answer |
| `c_questionID` | Security question response | `LB=id":` / `RB=,"question` | Question ID — included in the T03 security validation POST body |
| `c_referenceNumber` | Generate reference response | `LB=data":"` / `RB="}` | Auto-generated merchant reference — used as `msisdn` in registration and as the `merchantVal` URL path parameter |
| `c_token` | Merchant registration response | `LB=genToken":"` / `RB="}` | Generated token — submitted in the T06 merchant validation `multipart/form-data` POST |

---

## 🗂️ Parameterisation

### p_username.dat — Credentials file (2 columns, comma-delimited)

`p_pwd` is linked using **"Same line as p_username"** to keep credentials consistent per virtual user.

| Column | Parameter | Sample Value | Description |
|--------|-----------|-------------|-------------|
| 1 | `p_username` | theva1211 | Admin portal login username |
| 2 | `p_pwd` | *(masked)* | Admin portal login password |

**Selection method:** Sequential, new value each iteration.

### p_locality.dat

| Value |
|-------|
| Bengaluru-North |
| Bengaluru-South |
| Bengaluru-East |
| Bengaluru-West |

**Selection method:** Random, new value each iteration. Ensures each virtual user registers a merchant in a different locality.

### p_randomLetter.dat

| Values |
|--------|
| A, B, C, D, E, F, G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V, X, Y, Z *(25 letters — W excluded)* |

**Selection method:** Random, new value each occurrence. Five independent draws are made per iteration via `lr_param_sprintf` to construct a unique 5-character merchant name (e.g. `BKRTM`).

### p_URL.dat

| Value |
|-------|
| http://124.123.109.112:8701/ |

**Selection method:** Sequential, loaded once. Update this file to point to a different MFS environment.

### Runtime-generated Parameters

| Parameter | Type | Range / Format | Description |
|-----------|------|---------------|-------------|
| `p_bankAccountNumber` | Random number | 100000000 – 999999999 | 9-digit bank account number generated fresh each iteration |
| `p_contactNumber` | Random number | 100000000 – 999999999 | 9-digit contact number generated fresh each iteration |
| `p_date` | Date/Time | `YYYY-MM-DD` (current date) | Auto-generated registration date appended with fixed time `T07:42:25.892Z` in the request body |

---

## ⚙️ Runtime Settings

| Setting | Value |
|---------|-------|
| Think Time | 5 seconds (global `thinktime` variable in `globals.h`) — disabled in replay via `NOTHINK` |
| Iterations | 1 (increase for load runs) |
| Log Level | Extended logging with parameter substitution |
| Browser Emulation | Firefox 148.0 (custom user agent) |
| HTTP Version | 1.1 |
| Keep-Alive | Enabled |
| SSL Version | AUTO |
| Screen Resolution | 1920 × 1080 |

---

## 🧪 Development

### Adding More Test Users

To add more admin users for load testing, append rows to `p_username.dat` following the same comma-delimited format:

```
username,password
newadmin1,Password123**
newadmin2,Password456**
```

> Ensure each user account is pre-registered and active on the MFS Admin Portal before running.

### Updating the Target Environment

```bash
# Edit p_URL.dat and replace the existing URL
http://your-new-mfs-environment:port/
```

### Adjusting Think Time

Edit `globals.h` and update the `thinktime` variable:

```c
int thinktime = 3;   // Change to desired think time in seconds
```

> Note: Think time is currently set to `NOTHINK` in `default.cfg`. To apply recorded think times during replay, change `Options=NOTHINK` to `Options=RECORDED` in the `[ThinkTime]` section.

---

## 🐛 Troubleshooting

**HTTP 401 Unauthorized on any request after T02**
```
c_authToken was not captured correctly from the OAuth response.
Verify boundary strings: LB=access_token":"  RB=","token_type
Check that the /oauth/token endpoint returned a valid JSON token response.
```

**Security question answer rejected at T03**
```
The strcmp logic is hardcoded for two known question strings.
If the portal serves a different question, update the conditional
block in RegisterMerchant.c with the matching question text and answer.
```

**Merchant registration fails at T06 with reference number error**
```
c_referenceNumber was likely not captured in T05.
Verify boundary strings: LB=data":"  RB="}
Check the genReference endpoint response structure matches the boundaries.
```

**Merchant validation (merchantVal) POST fails**
```
c_token must be captured from the registerMerchant response in T06.
Verify boundary strings: LB=genToken":"  RB="}
Ensure the multipart/form-data submission includes the token field correctly.
```

**Script compiles but replay fails immediately**
```
Confirm the MFS Admin Portal is reachable at the URL in p_URL.dat.
Check network connectivity and VPN/firewall access to 124.123.109.112:8701.
```

---

## 📖 Documentation

- [LoadRunner VuGen User Guide](https://admhelp.microfocus.com/vugen/)
- [Web HTTP/HTML Protocol Reference](https://admhelp.microfocus.com/vugen/en/latest/help/function_reference/Content/wwhelp/wwhimpl/js/html/wwhelp.htm)
- [Correlation in LoadRunner](https://admhelp.microfocus.com/vugen/en/latest/help/Content/VuGen/c_correlation.htm)

---

## ⚠️ Known Considerations

- **T07 Logout** contains no HTTP request — logout is handled client-side only. The transaction is retained to maintain scenario completeness and consistent end-to-end response time measurement.
- **Security question logic** is hardcoded via `strcmp` for the question strings `"What is Your Mother name"` and `"Which is Your Country"`. If the portal rotates to a different question, `RegisterMerchant.c` must be updated with the new question-answer mapping.
- **Think time** is disabled (`NOTHINK`) in `default.cfg` for the current replay configuration. The `thinktime=5` variable in `globals.h` will only be applied if `Options=RECORDED` is set in the `[ThinkTime]` section.
- **`c_authToken`** correlation is critical — all API calls after T02 rely on the Bearer token being correctly captured and injected. A failed token correlation will result in HTTP 401 errors across all subsequent transactions.

---

## 🤝 Contributing

This is a performance testing project for the MFS Admin Portal. Contributions, additional scenarios, and improvements are welcome!

---

## 📄 License

For internal performance testing use only.

---

Built with ❤️ for Performance Testing

Made with: **LoadRunner** • **VuGen** • **Web HTTP/HTML** • **OAuth 2.0** • **REST API**
