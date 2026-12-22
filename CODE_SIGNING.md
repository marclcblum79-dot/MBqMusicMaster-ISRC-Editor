# Code signing policy

## Current status / Aktueller Status

There is currently **no public-trust code signature** on the project's binaries. The GitHub Actions workflow produces unsigned binaries from the repository. No use of the SignPath Foundation certificate is claimed.

The project is prepared for a future application to [SignPath Foundation](https://signpath.org/). Acceptance is subject to its review and [conditions](https://signpath.org/terms).

## Proposed maintainers and responsibilities

| Role | Proposed responsibility |
|---|---|
| Committers / Kommittierende | Marcel Blum and Moritz Blum (project maintainers) |
| Reviewers / Prüfende | Marcel Blum and Moritz Blum, with mutual review of changes where practical |
| Approvers / Freigebende | The maintainer(s) explicitly designated by both authors before the first signing request |

The actual GitHub accounts, permissions, and SignPath approvers must be recorded and confirmed before enabling signing. Use account-level MFA and appropriate repository protections. These are proposed roles, not a claim that permissions have already been assigned.

## Build and release integrity

- Source, build scripts, and workflow changes are reviewed by the maintainers.
- Builds originate from the public repository, not from externally supplied or unknown executables.
- Versioned portable and setup executables are built in CI.
- The portable executable is signed first; the installer must embed that exact signed executable before being signed in turn.
- Signing uses a provider-controlled process for verified build artifacts and requires manual release approval.
- The released files are verified and published with SHA-256 hashes and the corresponding GPL source.
- Credentials and private signing keys are never committed to this repository.

## Privacy

The editor does not transmit information to other networked systems. See [PRIVACY.md](PRIVACY.md).

## After provider acceptance

Only after acceptance and actual activation of the signing service, update this policy and the download/release page with the provider's required attribution, verified signing roles, and the genuine repository/account links. Do not claim that a build is signed until its Authenticode signature has actually been verified.
