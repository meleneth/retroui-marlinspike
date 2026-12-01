# RetroUI Marlinspike

C++20 / WebAssembly port of [RetroUI Rails](https://github.com/meleneth/retroui-rails), using Marlinspike SFCs and the Rails theme tokens. No React, Tailwind runtime, or Stimulus dependency.

## Showcase

```sh
docker compose up --build
```

Open http://localhost:12333. The final image serves only compiled browser assets.

## Consume as a library

Add this repository with FetchContent or add_subdirectory, link retroui::core, read the RETROUI_COMPONENTS target property and pass those SFC paths to marlinspike_add_application. Copy the RETROUI_THEME target property file to the served web directory and link it from your HTML alongside components.css. Set RETROUI_BUILD_SHOWCASE=OFF in consuming projects.

Initial slice: Button (six variants, four sizes, disabled state, callbacks), Badge (four variants), Card (header/default/footer render slots). Button links, arbitrary HTML options, full accessibility parity, declarative child tags, and the rest of the Rails component catalog are not implemented yet.

## Tests

```sh
cmake -S . -B build/native -DBUILD_TESTING=ON
cmake --build build/native
ctest --test-dir build/native --output-on-failure
```

GitLab CI is configured for native tests and a Wasm build; mirror/import this GitHub repository into GitLab to run it. Browser tests are a follow-up.
