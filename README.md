# Pebble 2 Watchface

A clean, readable watchface for the Pebble 2 (Basalt platform). Designed around maximum legibility — large uniform font, left-aligned rows, and a small icon prefix on each line so you can read it at a glance.

## What it shows

| Icon | Data |
|------|------|
| 🕐 Clock | Current time (12h or 24h based on system setting) |
| 📅 Calendar | Month and day |
| ☀️ Weather | Current temperature in °F (requires companion app) |
| 🦶 Foot | Step count for today |
| 🔋 Battery | Battery percentage |

## Requirements

- Pebble 2 (Basalt platform)
- [Rebble account](https://auth.rebble.io) and the Rebble app on your phone
- [CloudPebble](https://cloudpebble.repebble.com/ide/) for building and installing
- A weather companion app such as [Weatherman](https://apps.rebble.io) to push temperature data

## Building

This project is designed to be built entirely in CloudPebble — no local SDK install needed.

1. Sign in to [CloudPebble](https://cloudpebble.repebble.com/ide/) with Google, Apple, or GitHub
2. Click **Create** → **Pebble C SDK**
3. Set the platform to **basalt**
4. Replace the contents of `src/main.c` with the code from this repo
5. Under **Resources**, upload each PNG from `resources/images/` and assign the correct identifier (see table below)
6. Click **Build**, then **Install** to push to your watch over Bluetooth

## Resources

Upload these files under the **Resources** tab in CloudPebble and assign the matching identifier name:

| File | Identifier |
|------|------------|
| `resources/images/icon_time.png` | `ICON_TIME` |
| `resources/images/icon_date.png` | `ICON_DATE` |
| `resources/images/icon_weather.png` | `ICON_WEATHER` |
| `resources/images/icon_steps.png` | `ICON_STEPS` |
| `resources/images/icon_battery.png` | `ICON_BATTERY` |

Icons should be **18×18px, black and white PNG** with transparency. A good free source is [icons8.com](https://icons8.com) — export in iOS style at 18px.

## Weather

Temperature is received over AppMessage from a companion JavaScript app or a third-party weather app. The watchface listens on `KEY_TEMPERATURE = 0` and expects a string value (e.g. `"72"`). If no weather data has been received yet the face shows `---°F`.

## Project structure

```
src/
  main.c          — watchface logic
resources/
  images/
    icon_time.png
    icon_date.png
    icon_weather.png
    icon_steps.png
    icon_battery.png
package.json      — app metadata and resource definitions
wscript           — build config (managed by CloudPebble)
```

## License

MIT — do whatever you like with it.
