# Security Policy

## Supported Versions

The latest commit on the `main` branch is actively maintained.

## Security Measures Implemented

- **Bounded Input & Buffer Safety**: All console and file inputs use bounded `fgets`/`readLine` and `strncpy`/`snprintf` instead of unbounded `scanf("%s", ...)`.
- **No Shell Execution**: Screen clearing uses ANSI escape sequences (`\033[2J\033[H`) rather than `system("cls")`.
- **Atomic-Style File Persistence**: Flight and seat data files are written to temporary `.tmp` files and verified for write errors before replacing the target file.
- **Path Traversal Prevention**: `getDataFilePath` rejects path separators and `..` segments in filenames.
- **CSV & Delimiter Validation**: Commas are rejected in flight fields to prevent CSV record corruption.

## Reporting a Vulnerability

If you discover a security vulnerability, please report it privately via GitHub Security Advisories or contact the repository owner directly rather than opening a public issue.
