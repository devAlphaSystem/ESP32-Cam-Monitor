# ESP32 Camera Watchdog

Camera Watchdog runs on an ESP32 connected to your local network and watches IP cameras that support ONVIF. It checks the camera every few seconds, sends an email when the camera fails, and restarts the camera by itself when it hangs. The ESP32 itself serves a web dashboard with the camera state, live video, and settings.

## What the firmware does

- Finds ONVIF cameras on the network through WS-Discovery and stores the registry in the ESP32 memory.
- Tests ONVIF, RTSP, and the JPEG image capture of each camera, and classifies the state as online, unstable, recovering, or offline.
- Restarts the camera with the ONVIF SystemReboot command after confirmed failures. The minimum interval between restarts and the hourly limit are configurable.
- Sends email alerts through the Resend service when the camera goes down, comes back, or changes IP.
- Shows live H.264 video in the browser, with up to two viewers at the same time.
- Moves the camera to PTZ presets saved on the camera.
- Patrols a camera through an ordered list of its PTZ presets, waiting a set time at each one before the next move, while the patrol is on.
- Keeps a history of up to 2,500 warnings and errors in a dedicated partition. The history survives restarts and can be exported as CSV.
- Opens its own Wi-Fi network for setup when no Wi-Fi is configured or when it loses the connection for more than 2 minutes.
- Blinks the blue LED of the board, on GPIO 2, while the camera is not online.

## What you need

- An ESP32 board with 4 MB of flash, such as an ESP32 DevKit. It does not need PSRAM.
- A USB cable that carries data.
- A 2.4 GHz Wi-Fi network. The ESP32 does not use 5 GHz.
- An IP camera with ONVIF turned on, on the same network.
- PlatformIO on a computer running Windows, Linux, or macOS. To install it, use the PlatformIO IDE extension for Visual Studio Code or PlatformIO Core.

Email, NTP time, and dated messages need internet access. Monitoring, the dashboard, and the video work on the local network only.

## Installing the main firmware

1. Download the project from GitHub and open the folder in Visual Studio Code, or use a terminal inside the folder.

2. Copy `include/secrets.example.h` to `include/secrets.h`.

3. Fill in `include/secrets.h`.

   | Field                           | What it is for                                                                                             |
   | ------------------------------- | ---------------------------------------------------------------------------------------------------------- |
   | `WIFI_SSID` and `WIFI_PASSWORD` | Wi-Fi name and password. You can leave them empty, because you can set up the Wi-Fi from your phone later. |

   The admin password and the Resend email settings are not in this file. After the first start, set them in the dashboard under Settings, Device, Security and alerts. The admin password is the password the dashboard asks for before saving settings and running actions, and we recommend setting one. The Resend key starts with `re_`. Without it, the dashboard works and only the emails stay off.

4. Connect the ESP32 by USB and upload the firmware.

   ```
   pio run -t upload
   ```

   In Visual Studio Code, the same command is the Upload button in the PlatformIO bottom bar. If the upload fails, hold the BOOT button on the board while PlatformIO connects, and release it when the upload starts.

   On Windows, you can also double-click `install.bat` in the project root after preparing `include/secrets.h`. Enter the ESP32 COM port, such as `COM3`, and confirm with Y. The installer builds and uploads the Watchdog firmware while preserving saved settings, Wi-Fi credentials, and logs. Answering N cancels without changing the board.

5. Open the serial monitor to see the dashboard address.

   ```
   pio device monitor
   ```

   The ESP32 prints the IP and the address `http://camera-watchdog.local/` as soon as it connects to Wi-Fi.

To update the firmware later, run `pio run -t upload` again. The script `scripts/preserve_nvs_upload.py` stops the upload from erasing the saved settings.

## Updating from the dashboard

The flash has two firmware slots, so the dashboard can install a new version without a cable. A board that still runs firmware from before the two slots needs one upload by USB first, because the partition table changed. The log history is erased on that first boot, and the admin password and Resend settings now live in the dashboard, so set them again.

When a new version is published, a banner appears at the top of the dashboard, and Settings, Actions, Firmware shows an Update button. The ESP32 never updates by itself.

1. Open Settings, Actions, and select the Update button.
2. Read the warnings, type the admin password if the dialog asks for it, and confirm.
3. The ESP32 stops talking to the cameras and closes the live video. Your browser downloads the firmware from GitHub Pages and sends it to the ESP32, and the modal shows the progress.
4. The ESP32 checks the SHA-256 of the file, writes it to the second slot, and restarts. The page reloads by itself and shows a success message.

An error at any step appears in the modal, and the ESP32 goes back to monitoring the cameras. If the new firmware does not start, or does not stay up for 20 seconds, the ESP32 returns to the previous version by itself. Settings, cameras, Wi-Fi, and logs stay as they are.

Before the first update, set an admin password under Settings, Device, Security and alerts, because a board without a password lets anyone on the network change settings, and the update refuses to run without one. Also save the Wi-Fi network from the dashboard, under Settings, Device, Choose another Wi-Fi network. The published firmware has no Wi-Fi from `secrets.h`, so a board that only knows its network from that file would not reconnect after the update. The update refuses to run until the ESP32 is connected through a network saved from the dashboard.

The ESP32 checks the file against the checksum sent by the dashboard and does not verify a signature, and the dashboard uses plain HTTP. Anyone who knows the admin password can install any firmware, so use the update only on a network you trust.

The computer that opens the dashboard needs internet access.

## Publishing a firmware version

This section is for people who maintain a copy of the project.

1. Set `FIRMWARE_VERSION` in `src/firmware_core.cpp` to the new version, for example `0.26.1`, and commit.
2. Create a tag with the same number and a `v` prefix, and push it: `git tag v0.26.1`, then `git push origin v0.26.1`.
3. The workflow in `.github/workflows/release-firmware.yml` builds the firmware with the example `secrets.h`, creates a GitHub release with the file, and publishes `manifest.json` and `firmware-0.26.1.bin` on GitHub Pages. The build stops if the tag and `FIRMWARE_VERSION` differ.

Before the first release, open the repository settings, go to Pages, and set Source to GitHub Actions. Then go to Environments, open `github-pages`, and under Deployment branches and tags add a rule for the tag pattern `v*`, because the default rule only accepts the default branch and rejects tag deployments. A manual run of the workflow only builds, and never publishes. The dashboard reads `https://devalphasystem.github.io/ESP32-Cam-Monitor/manifest.json`. In a fork, change `UPDATE_MANIFEST_URL` in `src/dashboard_page.cpp`.

## Setting up Wi-Fi from your phone

If `secrets.h` has no Wi-Fi, or if the network does not respond for 2 minutes, the ESP32 opens the network `Camera-Watchdog-XXXX`, without a password. The last four characters differ from board to board.

1. Connect your phone to that network. On most devices the setup page opens by itself. If it does not, go to `http://192.168.4.1/`.
2. Choose your network from the list, sorted by signal strength. For a hidden network, tap Enter the network name.
3. Type the password and tap Test and connect.
4. The ESP32 tests the password, the IP address, and the signal quality. It saves the network only if the test passes.
5. Switch your phone back to your normal Wi-Fi and open `http://camera-watchdog.local/`.

The saved network stays in the ESP32 memory and survives restarts and power loss. It takes priority over the `secrets.h` network, which stays as a fallback. With the ESP32 already connected, the same page opens at `http://camera-watchdog.local/wifi`, or under Settings, Device, Choose another Wi-Fi network.

To protect the setup network with a password, set `WIFI_SETUP_AP_PASSWORD` in `include/app_config.h` to 8 to 63 characters. Without a password, phones show the notification to sign in to the network automatically, and the dashboard admin password is still required to save.

## Setting up the dashboard

Open `http://camera-watchdog.local/`, or the IP shown in the serial monitor. The Overview tab shows every registered camera with its latest image. If you see none, wait for discovery, which runs when the ESP32 starts and then every 5 minutes by default, or open Settings, Actions, and use Rediscover cameras.

If the camera does not appear, check that it and the ESP32 are on the same subnet and that ONVIF is turned on in the camera app.

The sidebar lists the registered cameras with their state. Select a camera there to open it, or to switch the camera that the other tabs show.

The dashboard tabs.

| Tab       | What it shows                                                                                                                                                         |
| --------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Overview  | How many cameras are registered, online, offline, and recovering, and a card for each camera with a JPEG image loaded when you open the tab.                          |
| Camera    | Live H.264 video or JPEG snapshots of the selected camera, the PTZ presets, the ONVIF, RTSP, and image results, and a collapsed section with development diagnostics. |
| Resources | Memory, flash, and Wi-Fi signal of the ESP32.                                                                                                                         |
| Settings  | All the settings, the admin actions, the diagnostics, and the logs, in sections.                                                                                      |

The Settings sections.

- Device. Local address, Wi-Fi selection, dashboard refresh, the status LED, and a switch that shows or hides the development diagnostics on the Camera tab. Discovery and subnet scan options are in a closed group.
- Camera. Name and credentials for the selected camera. Snapshot timing, JPEG profile selection, RTSP port, and connection timeouts are in closed groups. These credentials do not change the camera account, and the saved password never returns to the browser. The patrol switch, the preset order, and the time until the next position for each preset are also here.
- Monitoring. Check interval, failure and recovery thresholds, and email alerts. Startup grace and the rediscovery threshold are in a closed group.
- Recovery. Automatic ONVIF restart, grace after restart, cooldown, counting window, and maximum restarts. All restart limits are visible.
- Actions. Manual operations grouped by selected camera, all cameras, and device maintenance. Removing registrations, resetting the restart limiter, clearing logs, and erasing data ask for confirmation.
- Diagnostics. The full state as JSON, with a copy button.
- Logs. The persistent history, with filters and CSV export.

Save changes applies to all settings of the displayed scope, either the device or the selected camera. Fields are locked while a save or restore is in progress. Advanced groups open automatically when a field needs correction. Restore device defaults also resets the local hostname. Restore camera defaults keeps the camera username and password, and turns the patrol off with an empty preset list.

Switching browser tabs keeps unsaved edits. Opening Wi-Fi setup asks before discarding them and waits for any pending operation to finish.

The boot Wi-Fi wait, email retry interval, LED blink interval, and the two snapshot URI retry parameters have no controls in the dashboard. Normal saves keep their stored values, and restoring defaults resets them with the other settings in their scope.

To start, follow this order.

1. Under Settings, Camera, enter the camera username and password, if needed.
2. Under Settings, Monitoring, turn on the email alerts.
3. Under Settings, Actions, run Check now and check the Camera tab.

The default values are a check every 15 seconds, a grace period of 90 seconds after power-on, three failures to declare the camera offline, and at most three restarts per hour, with 5 minutes between them.

### Live video

The Camera tab opens on Live, which negotiates the H.264 stream over RTSP and receives RTP interleaved on the same TCP connection, in both qualities. The ESP32 relays the packets to the browser on port 81 without decoding anything, and the browser plays the video. Snapshot, next to Live, shows JPEG images instead.

- The Standard quality uses the smallest H.264 profile of the camera with at least 640 by 360 pixels. The High resolution quality uses the largest profile. Its bitrate and keyframe size must fit the capacity of the camera, Wi-Fi, and ESP32; a large keyframe can still delay the video.
- The ESP32 opens one session at a time, so two viewers can only watch the same camera at the same quality.
- Cameras that send only H.265 do not work on Live. Use Snapshot for them.
- The video stops by itself when you switch to Snapshot or leave the Camera tab, and the camera is free again.
- While the live video of a camera is arriving, the periodic check uses it as proof that the camera works and does not ask for a snapshot. A camera busy with a heavy stream can refuse the snapshot, and that alone does not count as a failure. If the video stops arriving, the normal tests run again.
- Development diagnostics on the Camera tab shows the current live JSON without stopping the video. It includes fractional receive FPS over the last five rate samples, queued relay bytes, largest received frame, current RTP cumulative loss, and resync events. RTP cumulative loss follows RTCP semantics and can be negative when duplicate packets arrive; resync events accumulate since boot. The buffer shown by the player is available playback time, not capture-to-screen delay.
- The player stays as close to live as the stream allows. It keeps a playback reserve as long as the largest gap between frames in the last 30 seconds, up to 0.75 seconds, so those gaps do not freeze the picture. A gap longer than that cannot be hidden without leaving real time, so it gets no reserve: the picture holds on the last frame while a large keyframe arrives, then goes straight back to live. The wait message appears only when a hold lasts longer than the stream's own gaps. Playback still resumes as soon as data is available, without a forced pause timer.
- The JSON also reports viewer socket write waits, send call duration, minimum free relay stack in bytes, actual Wi-Fi power-save mode, and maximum TX power. Write-block count, total blocked time, maximum write wait, and maximum send call time accumulate since boot. Waits measure elapsed wall time until write progress or closure, including any relay work between retries; they are not TCP RTT measurements.
- When viewer writes free relay space, the relay retries a buffered RTP packet before waiting for socket readiness. This avoids an idle wait while a complete packet can already be forwarded.

### Patrol

The patrol moves the camera through the chosen presets in order, waits at each one for the time set for that position (5 to 3600 s, 30 s by default), and then starts again from the first. The last position's time is the wait before the loop restarts. Turn it on under Settings, Camera, or with the Patrol switch on the Camera tab, which asks for the admin password when one is set.

- The patrol runs while the camera is shown as Online or Unstable, and keeps running while someone watches the live video or the snapshots.
- Moving the camera to a preset by hand restarts the wait, and the patrol then continues in order.
- Presets missing from the camera are skipped.
- The patrol waits while the camera is in any other state, while an admin action runs, or while the ESP32 is low on memory.
- Only the first failure at each preset goes to the log, until a move to that preset works again.

### Security

The dashboard uses HTTP, without encryption, and is meant for the local network. Do not open port 80 or 81 on the router to the internet. Set an admin password under Settings, Device, Security and alerts, so that no one on your network can change settings, restart cameras, or install firmware.

The option Do not ask for the password for 30 minutes gives a permission to run admin actions without the admin password. The option appears only in the confirmation dialog that asks for the admin password. While the permission is active, actions still ask for confirmation, but not for the password. The permission also covers the PTZ arrows and the Wi-Fi setup page opened from Settings. The firmware install dialog has no such option, but it does not ask for the password while the permission is active. The browser keeps the permission for this tab, so it survives a page reload. The permission ends after 30 minutes, when you select Require password again under Settings, Device, Security and alerts, or when the ESP32 restarts. Erasing the ESP32 data or changing the admin password also ends it, so those actions and Restart ESP32 do not offer the option. Turning it on in another tab or browser ends the earlier one.

## Support firmwares

The `firmwares/` folder has two firmwares that help you test the board and clear the memory. The installers are Windows scripts, and each folder has an `install.bat`.

| Folder    | What it does                                                                               |
| --------- | ------------------------------------------------------------------------------------------ |
| `minimal` | Erases the whole flash and uploads a test firmware, with a page that shows the board data. |
| `zeroed`  | Erases the whole flash and uploads nothing.                                                |

### Before using the installers

- Install PlatformIO Core. The installer looks for `platformio.exe` in `%USERPROFILE%\.platformio\penv\Scripts`, then in the PATH. To use another path, set the environment variable `ESP32_PLATFORMIO_EXE`.
- Create `include/secrets.h` as described above. The `minimal` firmware uses the Wi-Fi from that file.
- Find the COM port of the ESP32 in the Windows Device Manager. You may need to install the USB driver of the board, such as CP210x or CH340.

To run an installer, double-click the `install.bat` in the folder, enter the port, such as `COM3`, and confirm with Y. Answering N cancels without changing the board.

Both modes erase everything, including the main firmware, the settings, the saved Wi-Fi network, and the logs. Use them only when you really want to wipe the board.

### minimal

Builds and uploads a diagnostic firmware. It connects to the Wi-Fi from `secrets.h` and shows the page `http://esp32-recovery.local/` with the chip model, memory, flash size, last reset reason, uptime, IP address, signal, and MAC. The page refreshes every 3 seconds, and the blue LED blinks every half second. Use it to confirm that the board, the antenna, and the Wi-Fi work.

### zeroed

Erases the entire flash, including the bootloader, settings, NVS, and logs. The board stays without firmware until you upload another one. Use it to return a board to its factory state before reusing it.

## Troubleshooting

- The `.local` address does not open. Use the IP that the serial monitor shows. On Windows, the `.local` address depends on the mDNS service, which a VPN or firewall may block.
- The ESP32 does not connect to Wi-Fi. Confirm that the network is 2.4 GHz and that the password is right. After 2 minutes, the `Camera-Watchdog-XXXX` network opens so you can fix it.
- The camera is not found. See the section on setting up the dashboard, and check that the camera accepts ONVIF without IP blocking.
- The live video stutters. Switch the quality to Standard and close other tabs that are watching the camera.
- The upload fails. Replace the USB cable, check the port in `upload_port`, and hold the BOOT button during the connection.
- I forgot the admin password. The password is saved in the ESP32 memory with the cameras, settings, and saved Wi-Fi networks. To clear it, connect the ESP32 by USB and erase that memory, then set everything up again. On Windows, replace `COM3` with the port of the board:

  ```
  "%USERPROFILE%\.platformio\penv\Scripts\python.exe" "%USERPROFILE%\.platformio\packages\tool-esptoolpy\esptool.py" --port COM3 erase_region 0x9000 0x6000
  ```

## License

The project uses the MIT license. The full text is in the `LICENSE` file.
