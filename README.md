# ⚠️ DISCLAIMER ⚠️

### This malware is STRICTLY for educational and entertainment purposes ONLY. I do not owe any responsibility for any hardware or software damages caused by this. You know what you came here for.

# Optmizer (Quantizer ft. TruLone)

* A quick little malware that I made (remake of Quantizer by wipet) that applies shaders on the screen using a layered window.
* It randomizes between 16 layered shaders, 7 GDI effects and 12 audio sequences for 5 minutes before forcefully shutting the system down.
* Deletes system files and writes heavy restrictive policies to the registry.
* Overwrites the bootloader (as well as zeroing out the MFT on Windows XP systems until the system can no longer endure it)
* **Erases UEFI environment variables, bricking machines on said firmware**
* Features FLOAT type audio sequences, compared to traditional PCM audio sequences
* Also features a custom corrupted message box similar to Monoxide
* Behavior can be modified using the following registry values in HKCU\Software\Optmizer: DWORD 0x1 on EnableSafeMode to enable Optmizer's safe mode, and DWORD 0x1 on DisableLayeredWindow renders shaders on the desktop directly instead of on a layered window.

# Notice
This malware requires the Visual Studio C++ 2017 Redistributable to work, as it was developed on this toolset for compatibility with XP.

I've also decided to open-source this malware. However, I've added the **AGPL-v3.0 license**, which in short means that you must open-source your project and also apply the AGPL-v3.0 license if you choose to use my code, otherwise you're violating the terms of the license. It's not nice to take other people's work and claim it as yours, so do as the license states.
