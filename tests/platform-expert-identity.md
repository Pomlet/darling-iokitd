# Platform expert identity

Build platform-expert-identity.c against IOKit and CoreFoundation and run it under Darling in a prefix with no `org.darlinghq.platform` overrides.

Checks:
1. `hw.model` is `Darling1,1`.
2. IOPlatformExpertDevice exists, its `manufacturer` is `Darling`, its `model` is `Darling1,1`, and it has no `board-id`.

Before the change the model was a real Mac's (`MacBookPro16,1` with its board ID on Intel) and the manufacturer was Apple's.
