# SmartHomeTest

Git/GitHub training exercise: repository workflow (branches, merges, pull requests)
plus a GitHub Actions pipeline that compiles an Arduino sketch and publishes the
compiled `.hex` as a build artifact.

## Structure

```
SmartHomeTest/
├── .github/workflows/build.yml   # CI: compiles the sketch, uploads .hex artifact
├── examples/main.ino             # Arduino sketch compiled by CI
├── led.c                         # LED program used for the base git exercise
├── scripts/setup.sh              # Local build setup script
└── README.md
```

## CI

On every push or pull request, `.github/workflows/build.yml` compiles
`examples/main.ino` for `arduino:avr:uno` using `arduino-cli` and uploads the
resulting `.hex` file as a workflow artifact.
