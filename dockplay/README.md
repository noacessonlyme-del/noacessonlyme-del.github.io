# Dock Play

Play your own PS5 from your Android phone, at home or away, over Tailscale. It also opens Moonlight for your PC.

Dock Play is a modified version of [Momiji](https://github.com/yazanj082/momiji) by Yazan Jarrar, which is built on Chiaki and chiaki-ng. It is licensed under the AGPL-3.0, like Momiji. The source is Momiji at the commit named in `.github/workflows/dock-play.yml`, plus `dock-play.patch`.

Not affiliated with Sony Interactive Entertainment, Tailscale or Moonlight.

## The pairing payload

`linkdev.elf`, inside the app, is [linkdev-headless](https://github.com/BlackBearRevived/linkdev-headless) by John Törnblom and BlackBearRevived (GPL-3.0-or-later), commit `a562a61`, unchanged. It is built with the [PS5 payload SDK](https://github.com/ps5-payload-dev/sdk) at commit `dfcd88c`, for firmware 14.42 support:

    prospero-clang -O2 -DVERSION_TAG=\"a562a61-dockplay\" -o linkdev.elf main.c regmgr.c -lSceRegMgr -lSceUserService -lSceRemoteplay
