# Maintainer handover: 35 accepted workbench command corrections

This note is for the maintainer of the forthcoming ApolloOS R10 source.
It records work done against the frozen reference tree. It does not ask
for a pull request against that tree.

## Where the work is

- Frozen reference: https://github.com/ApolloTeam-dev/ApolloOS
- Frozen parent: `d08427416c7ce7676b06941d3a8994c9d05d69db` (master, merge of pull request 168). `README.md` in that commit already states that the repository is frozen, that pull requests are disabled, and that an ApolloOS R10 replacement will be released.
- Integration record on the frozen repository: https://github.com/ApolloTeam-dev/ApolloOS/issues/189
- Integration branch: `integrate/accepted-workbench-commands`
- Integration tip: `37602398077c2253b3b7774202ef30af2bebd951`
- Fork: https://github.com/AmanitaHouse/ApolloOS/tree/integrate/accepted-workbench-commands

The tip contains the original 35 correction commits and the merge commits that brought them together. The original correction branches and their commit hashes are unchanged. No history was rewritten.

## What was validated

On 15 December 2026 the 28 host harnesses under `developer/debug/test/` that define a `run` target were run on this tip. Each reported `failed=0`. `harness-ran=28` and `harness-failed=0`.

That run is host compilation of the command sources with AddressSanitizer and UndefinedBehaviorSanitizer. It is not an ApolloOS process. Native ApolloOS runtime was not executed. The existing AmigaOS ApolloCrossDev compiler cannot compile these AROS sources (`aros/macros.h` is absent). The ApolloOS meta-make tree was not configured, and no compiler was installed. `developer/debug/test/freetype`, `uae` and `uae-tmpl` have no `run` target and were not part of the result.

## How to transfer the corrections

`ApolloTeam-dev/ApolloOS.R10`, the name used for the replacement source, was not published on 15 December 2026 (the GitHub repository lookup returned 404). The same lookup found no `ApolloOS-R10`, `ApolloOS-Port` or `ApolloOSR10` repository under `ApolloTeam-dev` or `WDrijver`. `WDrijver/ApolloOS` is an older personal fork, last pushed on 2 March 2026, and its readme does not contain the freeze notice. `ApolloTeam-dev/ApolloSoftware` is the maintained catalogue of drivers, libraries and tools installed by ApolloUpdate. It is not this operating-system tree.

The published contribution process, in the frozen readme, is to contact @WillemDrijver on Apollo Discord. Pull requests to `ApolloTeam-dev/ApolloOS` are disabled. No further issue was opened there for this handover.

When the R10 repository exists, transfer the 35 non-merge commits below, not the merge commits. Cherry-pick them onto the corresponding files if those files still match `d084274`, or apply each commit's diff. Check the result against the host harnesses in the same commits. Leave the original branches on the fork until that transfer is accepted.

## The 35 commits

Each line is the original commit. The upstream issue is the frozen-repository record of that correction.

| Commit | Subject | Issue |
|---|---|---|
| `863cca6c6ab49dc1d47b5a820f1b432b8f7cc04d` | Search: keep a literal CASE pattern unchanged | 170 |
| `ebbe6b33c6e46a3848eb1094de5e7a33af625598` | Search: match a CASE filename without folding it | 170 |
| `0625f891b24723a53a49b433916c0d3506d7cfad` | Sort: compare each CASE character from the selected column | 171 |
| `54518cd48ad1b559da0f0578f85621c1f60c459c` | Sort: do not read past an unterminated final line | 171 |
| `5d1597500595742293dd9a1e9b2bc6eae9ba94e0` | Sort: do not read before a blank line | 171 |
| `27bb355531cdf454673030d59d15113e6f3f3625` | Sort: compare only the bytes inside both lines | 171 |
| `2e8c3e2125ba005239c9c9a057213e32e48ccafd` | Delete: do not index an empty name | 172 |
| `7547e0201e8680584ab76d4a840a82c03ba17ac8` | Delete: do not match or delete an empty name | 175 |
| `0d5cd7d103fe3e959f6be0a08b06db2834c161f6` | Date: report a failed write after setting the time | 173 |
| `86a4590552c37a9669e559c414fc109c429a7c49` | Protect: report a quiet protection failure | 174 |
| `6793af97debad7b76914002047a594e3db122eec` | Touch: do not replace a file when its date cannot be set | 176 |
| `658e4926e66604c39826f18bd9df9782f9a9efa1` | Touch: create a missing file without replacing an existing one | 176 |
| `c255f662c4689a1550d07ea042eada20fb73aa1b` | Filenote: keep an earlier comment failure | 177 |
| `7a3af98a28c4c94e6cf8a0e03442e74c575b5c58` | Type: do not type an opened file again after an error | 178 |
| `c3589070055160c3f28c602ca9ce6088a4b9b769` | Copy: report a failed direct delete | 179 |
| `bafd77ab2a6c1bc81fe5754d57ba28d0e5e5169f` | Copy: report a failed non-filesystem copy | 181 |
| `defe09a7dc50b74eab511c77bf59ad4232d99b71` | Which: report a failure to allocate the file info | 180 |
| `211e37dc3bb8c0014a2690875ac7825bf9c7e012` | Info: report allocation and scan failures | 182 |
| `cda8503643ec8e241ae6396de7526cc33e0506d9` | Version: do not read before an empty name | 183 |
| `1bb37b5d50a7791774b7e1639ee0a3e3e1704db0` | Lock: report a failed write-protect change | 184 |
| `d39b7388c1e4afa780baa5321bd728228eb91050` | SetDate: report a date that was not set | 185 |
| `e80bf0b2c852b489f446e4541dcdb9906460efa5` | RequestChoice: free the gadget text if the body cannot be built | 186 |
| `1a627570ca7d52d60c49735f6d48c4696fac5993` | SetClock: report a system time that was not set | 187 |
| `a6198183f27c17fc0a832ffb9a88e80b2bdafeea` | List: free the pattern buffer when parsing fails | 188 |
| `0585c939c15dfbb8224a286b61738b46321336a9` | Execute: free the injected argument buffer | 190 |
| `c7b22970d0aee4fcaeb2bf54365ab7a2fe3731d8` | Run: close handles when no command is started | 191 |
| `32e05fe5fba686dff4cd1bf41e03351589ff085e` | Resident: free the list when a node cannot be allocated | 192 |
| `ca260c54d03beb74643bcd4bad56b2238b37f621` | MakeLink: keep the error from a link that was not created | 193 |
| `cb17389bc96c7d1445d543939682bc1785640dbe` | Install: report a volume that was not opened | 194 |
| `256ec5adf706a4b9fb1abee69e9b34d248ef2e9f` | Install: report a missing stage file and a device name that does not fit | 194 |
| `284de82ebe5a86866fe26652e12245b70c317c2b` | Path: free the reset list and a directory that was not added | 195 |
| `3257bd96f5a10143482fb77e76945819f1370d58` | DiskChange: keep the error from a change that did not run | 196 |
| `8611b5ec9b73770e38d96e8ba72c698db2a2b2b0` | Break: warn when the process does not exist | 197 |
| `b203a5b6c0c25b3616e31ad114f19d3c70ce27d3` | Alias: warn when the alias is not defined | 198 |
| `eea67c564c06945c46c588f14e14ee3d12402499` | MakeDir: keep the error when ALL cannot lock the volume | 199 |

The six commits accepted with this handover are the last six rows. They were merged into `37602398` without changing those hashes.
