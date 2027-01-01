---
inclusion: always
---

# Language Conventions

Every artifact written to disk is in English, whatever language the user chats in.

## Code Comments
- Write all code comments in English: inline, block, Doxygen/doc comments, and TODO/FIXME notes.
- When editing code that already has non-English comments, write new comments in English. Translate existing ones only when you touch that code or the user asks.

## Documentation
Write all documentation in English, including:
- Spec documents: `.kiro/specs/**/requirements.md`, `design.md`, `tasks.md`
- Developer docs under `doc/` (including release notes)
- READMEs, whitepapers, and design notes

## Commit Messages
- Write commit messages in English, in the Conventional Commits style used in the history: `type(scope): Summary`, e.g. `feat(cvm): Add opcode v2 activation`, `docs(release-notes): ...`, `chore: ...`.

## Identifiers, Logs, and User-Facing Strings
- Follow existing codebase conventions. These are English in practice.
- Identifiers: English names in the existing Bitcoin-derived style. Keep legacy `bitcoin` naming where the code already uses it.
- Log messages (`LogPrintf`, `LogPrint`) and RPC help text: English.
- Translatable strings: write the English source string and wrap it in the existing translation helper, `tr("...")` in Qt code (`src/qt/`) and `_("...")` in core code. Do not hand-edit the locale files in `src/qt/locale/` (`bitcoin_*.ts` / `.qm`).

## Conversation
- Chat replies may use the user's language.
- Code, comments, docs, commit messages, and any other file content stay in English, even when the user writes in another language.
