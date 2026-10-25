# PTD1 Protocol

This document records the HTTP protocol required by the original PTD1 Flash
client.

Protocol behavior is categorized as:

- **Confirmed**: observed directly from the client or a known reference.
- **Implemented**: supported by PTD1 Revive.
- **Unknown**: still being reverse-engineered.

The PHP and Docker reference implementations by JordanPlayz158 are useful
behavioral references. They are not runtime dependencies of this project.


## Provisional local development endpoints

The following endpoints exist to exercise the account service while the original
client protocol is being researched. They are **not confirmed original-client
endpoints**:

| Method | Path | Purpose |
| --- | --- | --- |
| `GET` | `/health` | Health check, returns `{"status":"ok"}` |
| `POST` | `/api/accounts/register` | Create a local account from JSON `username` and `password` fields |
| `POST` | `/api/accounts/login` | Verify local credentials from JSON `username` and `password` fields |

These development endpoints will need to be adapted after the Flash client's
actual request fields, response formats, and session behavior are confirmed.
