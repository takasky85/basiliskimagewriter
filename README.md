# Basilisk II with ImageWriter printing to file

A small patch to [kanjitalk755/macemu](https://github.com/kanjitalk755/macemu)
(Windows only). A serial port set to `FILE` now answers the ImageWriter's
`ESC ?` identity query, so the Mac driver can go on to send the page.

## Download
Open the **Actions** tab, pick the newest green **Build Windows** run and
download the `BasiliskII-ImageWriter-YYMMDDHHMM` artifact.

## Use
1. Copy `BasiliskII-ImageWriter.exe` (and any DLLs in the zip that your folder
   does not already have) into the folder holding your `BasiliskII_prefs`.
2. In the prefs file:

       serialb FILE
       portfile1 C:\Users\Public\macprint.bin

3. In the Mac: turn QuickDraw GX off, make AppleTalk inactive, choose
   **ImageWriter** and the printer port in the Chooser, and print.

Each job is saved as `macprint-YYMMDD-HHMMSS.bin`. A log of the conversation is
written to `macprint.bin.log`.

The reply is `IW10C` (colour ImageWriter II). To try another, add a prefs line
such as `iwid IW10`.

## Licence
Basilisk II is GPL v2 or later; this patch is under the same terms.
