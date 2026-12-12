# linked/

Files that **apps rewrite themselves**: VS Code, Claude Code, process-compose
and OpenLogi settings, and Neovim's plugin lockfile.

Everything under `home/` is copied into `$HOME` by `chezmoi apply`, so if an app
saved a change to its copy, the next apply would overwrite it. The files here
are different: chezmoi puts a **symlink** in `$HOME` that points back to this
folder, so whatever the app writes lands straight in the git working tree,
ready to commit.

| File in this folder | Symlink in $HOME | Defined by |
|---|---|---|
| `nvim/nvim-pack-lock.json` | `~/.config/nvim/nvim-pack-lock.json` | `home/dot_config/nvim/symlink_nvim-pack-lock.json.tmpl` |
| `claude/settings.json` | `~/.claude/settings.json` | `home/dot_claude/symlink_settings.json.tmpl` |
| `process-compose/settings.yaml` | `~/.config/process-compose/settings.yaml` | `home/dot_config/process-compose/symlink_settings.yaml.tmpl` |
| `openlogi/config.toml` | `~/.config/openlogi/config.toml` | `home/dot_config/openlogi/symlink_config.toml.tmpl` |
| `vscode/settings.json` | `~/Library/Application Support/Code/User/settings.json` | `home/private_Library/Application Support/Code/User/symlink_settings.json.tmpl` |
| `vscode/keybindings.json` | `…/Code/User/keybindings.json` | `…/symlink_keybindings.json.tmpl` |
| `vscode/snippets/santi-snippets.code-snippets` | `…/Code/User/snippets/santi-snippets.code-snippets` | `…/snippets/symlink_santi-snippets.code-snippets.tmpl` |

`nvim-pack-lock.json` records the exact commit of every Neovim plugin. Neovim
rewrites it on install and on `:lua vim.pack.update()`; commit it so every
machine gets the same plugin versions.

`claude/settings.json` holds Claude Code's user-level settings. An empty
`attribution.commit` / `attribution.pr` stops it adding "Co-Authored-By" and
"Generated with Claude Code" lines to commits and pull requests.
`deniedMcpServers` hides personal claude.ai connectors (finance, gaming,
health, mail, media, chats…) from Claude Code; they stay connected for Claude
Desktop and the web. Each entry names a server as Claude Code lists it
(`claude.ai <Name>`). New connectors show up until they are added here.

`process-compose/settings.yaml` selects the `Custom Style` theme
(`home/dot_config/process-compose/theme.yaml`), which uses only the terminal's
default and ANSI palette colours so the TUI follows Ghostty's light/dark
switch. process-compose rewrites this file when the theme or sort order is
changed in the TUI (Ctrl-T, sort keys).

`openlogi/config.toml` holds OpenLogi's app settings and, per device, the
button and gesture bindings and SmartShift. Devices are keyed by the device's
own ID (`unit:…`), so the same mouse gets the same bindings on every Mac.
OpenLogi rewrites the file on every change in its UI. It follows the symlink,
so its `config.toml.lock` and `config.toml.backup.*` files land in this folder;
`.gitignore` keeps them out of git. The socket and session files stay in
`~/.config/openlogi` and are runtime state.

The VS Code links are only created on Macs where VS Code is installed
(see `home/.chezmoiignore`).

To add another app: put its file here, then create
`home/<target path>/symlink_<name>.tmpl` containing
`{{ joinPath .chezmoi.workingTree "linked/<app>/<name>" }}`.
