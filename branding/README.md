<!-- header -->
<p align="center">
  <a href="https://github.com/Gorgogito/NovaDesk">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="../branding/novadesk-logo-on-dark.svg">
      <img src="../branding/novadesk-logo-on-light.svg" width="240" alt="NovaDesk">
    </picture>
  </a>
</p>

<p align="center">
  <a href="https://github.com/Gorgogito/NovaDesk"><strong>Website</strong></a> ·
  <a href="https://github.com/Gorgogito/NovaDesk/releases">Download</a> ·
  <a href="https://github.com/Gorgogito/NovaDesk/blob/main/guides/desktop.md">Documentation</a> ·
  <a href="../README.md">NovaDesk README</a>
</p>
<!-- /header -->

# NovaDesk logo

An N, divided by one even gap into its first stroke with the diagonal and its last stroke. Two parts make one whole, like the two computers in a session.

| File | Use |
| --- | --- |
| `novadesk-logo-on-dark.svg`, `novadesk-logo-on-light.svg` | The mark with the name. The usual choice |
| `novadesk-mark-on-dark.svg`, `novadesk-mark-on-light.svg` | The mark alone, where the name is already nearby |
| `novadesk-icon.svg`, `novadesk-icon.png` | Application icon, avatars and favicons. Works on any background |
| `…-black.svg`, `…-white.svg` | One color, for print, engraving and stamps |

| Color | Value | Where |
| --- | --- | --- |
| Ink | `#0B0F14` | The N and the name on light backgrounds. The background of the icon |
| White | `#FFFFFF` | The N and the name on dark backgrounds |
| Nova blue | `#22D3EE` | The second part on dark backgrounds |
| Deep blue | `#0A8FAD` | The second part on light backgrounds |

- Leave clear space around the logo, at least as wide as the stem of the N.
- Don't show the mark below 16 pixels or the full logo below 20 pixels high.
- Don't stretch, tilt, outline or recolor it, and don't add shadows or gradients.

`src/brand.h` draws the same shapes inside the application. Run the `NovaIcons` target from the project root after changing them. It writes `packaging/NovaDesk.ico` and `packaging/NovaDesk.icns`.

The name is set in [Instrument Sans](https://github.com/Instrument/instrument-sans), weight 640, and converted to outlines. The SIL Open Font License 1.1 allows its use in a logo.

<!-- footer -->
<p align="center">
  <a href="https://github.com/Gorgogito/NovaDesk"><img src="../docs/mark.svg" width="40" alt="NovaDesk"></a><br>
  <sub><a href="https://github.com/Gorgogito/NovaDesk">github.com/Gorgogito/NovaDesk</a> · Based on <a href="https://github.com/Fluxdeskk/FluxDesk">FluxDesk</a> by TLK Industries</sub>
</p>
