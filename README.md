# Poseidon's Automated Fish Tank

An automated smart aquarium project pairing a **self-contained HTML5 / CSS3 / JavaScript monitoring & simulation dashboard** with **Arduino closed-loop control firmware**.

## Highlights

- **Self-contained frontend (`index.html`)** — open directly in any browser or deploy straight to GitHub Pages with zero build step or broken external links.
- **Live animated aquarium canvas** — visualizes swimming fish, aerator bubbles, plants, heater glow, water level drops/top-offs, turbidity fog, LED lighting cycles, and falling food pellets.
- **Closed-loop automation rules** — hysteresis-based temperature control (heater/cooling fan), automatic evaporation top-off pump, turbidity filter boost, pH drift alerts, and scheduled auto-feeding.
- **Interactive disturbance testing** — inject Heat Spikes, Cold Drops, Evaporation, Cloudy Water, or pH Drift to watch automated recovery in real time.
- **Arduino firmware (`firmware/`)** — complete `poseidon_aquarium.ino` + `poseidon_config.h` for DS18B20, HC-SR04, pH, turbidity, 4-channel relay board, SG90 feeder, and PWM LED strip.

## GitHub Pages Deployment

1. Extract the zip and push to your GitHub repo's `main` branch.
2. Open **Settings → Pages → Build and deployment → Source: GitHub Actions**.
3. The included `.github/workflows/deploy.yml` publishes `index.html` automatically.
