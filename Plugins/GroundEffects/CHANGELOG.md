# Changelog

## 1.0.9

- Built with the plugin SDK headers of POEFixer 438. Nothing changes in what the plugin does.

## 1.0.8

- Above "Most circles at once" the effects nearest to you keep their circles, the one you stand in first.
- "Only hostile effects" leaves out your own and your allies' effects (needs POEFixer 426).
- An effect whose side could not be read at first is read again instead of staying unmarked.
- The discovery list counts an effect once, and its log has every field on every line.
- Settings that cannot be saved are named in the program log with the cause, and a power loss right after a change no longer empties them.

## 1.0.7

- Built with the current plugin SDK headers (desktop 398: Path of Exile 2 1.0). Nothing changes in what the plugin does.

## 1.0.6

- Built with the current plugin SDK headers (desktop 396: the Well of Souls offers; desktop 395: merchant tab listings and item granted skills). Nothing changes in what the plugin does.

## 1.0.5

- Built with the current plugin SDK: a controller that is not XInput reports no port (-1) even when ready.

## 1.0.4

- Follows the program language (ten languages).
- A long text typed in another alphabet (Cyrillic, Thai, Chinese) is no longer cut in the middle of a letter.

## 1.0.3

- Works with the separate menu window (POEFixer 366): the host hands the plugin the right drawing context for its settings tab and for its overlay.

## 1.0.2

- Rebuilt with the updated plugin SDK headers (POEFixer 365 adds optional calls for UI control names, stash objects and tabs, wider entity scans and the host automation flag). No change in what the plugin does.

## 1.0.1

- The "?" next to a section title now sits in its own gap instead of on the section's line.
- Diagnostics now looks the same as in the other POEFixer plugins.
- The bottom of the settings tab names the plugin's original author, as in the other plugins maintained by POEFixer.

## 1.0.0

- First release maintained by POEFixer.
- Circles now stay on the ground while the camera moves instead of trailing behind it, and a circle at the
  screen edge keeps its visible part instead of changing shape.
- Much lighter on performance: each effect is read once, only possible ground effects are looked at, and the
  search is spread over frames so the game never stutters.
- New settings tab in the POEFixer style: grouped cards, explanations on every option, reorderable rules,
  restore default rules, overall opacity, and a Diagnostics section.
- Names are outlined so they stay readable on bright ground; circles get a thin dark edge.
- Discover effects lists each kind of effect once and can add a rule for it in one click.
- Settings are saved safely and automatically; your old settings are taken over.
