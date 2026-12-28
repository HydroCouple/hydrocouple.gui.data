# Changelog

User-visible changes are recorded here using the OpenSWMM repositories’
conventional-commit and release-note conventions.

## [Unreleased]

## [0.2.0] - 2026-12-28

- **Three extensions instead of one.** Elevation data (`org.hydrocouple.swmmvis.data.terrain`), USGS observations (`org.hydrocouple.swmmvis.data.usgs`) and Precipitation: NOAA Atlas 14 and design storms (`org.hydrocouple.swmmvis.data.noaa`) replace the combined `openswmm.gui.data`. Each can be turned on, updated and released on its own. SWMMVis moves the saved settings to them once. In the Analysis Toolbox each has its own folder.
- Offer two ribbon placements, Toolbox only and Shared Data tab. The three extensions share one Data tab, so a saved "Separate Data tab" now shows that tab.
- The precipitation extension no longer contains GDAL.
- Correct the privacy statement: it left out downloads, the USGS API key, the record-period lookup and NOAA.
- Apply a design storm in a new scenario when the model keeps history. The storm tool offers "Apply in a new scenario", checked, with a scenario name: it creates the scenario at the current revision, switches to it and commits the storm there as one revision. With uncommitted changes it changes nothing and asks you to commit or park them first.
- Elevation searches find tiles in builds made with MSVC or Apple Clang 17. Each tile's outline was built wrongly there, so the search found none.
- Release packages for Windows, Linux and macOS (Apple silicon and Intel) with a manifest for each extension, for the HydroCouple Registry.
- Require GUI SDK 1.14 for scenarios (`IScenarioService`).

## [0.1.0] - 2026-12-15

First release, the version bundled with SWMMVis built from `swmm6_gui`.

- Retry DEM and USGS previews and downloads after HTTP 500, 502 and 504 responses and network timeouts, as well as 429 and 503. The National Map catalogue returns 504 when a search exceeds its 29-second gateway limit, which previously failed the preview on the first attempt.
- Wait up to 60 seconds, instead of 30, for a catalog preview response, so a search slower than the National Map's 29-second gateway limit ends in a retried 504 rather than an unretried "Operation canceled".
- Add live NOAA Atlas 14 frequency evaluation and a Design Storm Builder with in-memory comparison curves and explicit model series/gage application; NOAA responses and candidates are not cached or saved locally.
- Require GUI SDK 1.12 for verified native rainfall units and authored gage metadata; compact applied storm provenance participates in model undo/redo.
- Require GUI SDK 1.11 and expose USGS and elevation as independent tagged Analysis Toolbox tools, with separate previews, dockable panels, timestamped run history, results and cancellation.
- Make the Data ribbon optional: choose Toolbox only (default), a shared Data tab or a separate Data tab in extension preferences.
- Freeze a viewport preview's area at Preview, as for polygons: panning, zooming, map resizes and canvas CRS changes no longer disable Download or export, or cancel pending work. Preview again to search a new view.
- Limit the USGS download period to the union of the selected sites' published records for the chosen measurement and interval, pulling the chosen dates inside it.
- Require GUI SDK 1.9, whose interfaces use descriptive names (`IModelEvents`, `ISessionEvents`, `IViewEvents`, `IActivityEvents`, `IViewControls`, `IProgress`, `ITimeSeriesLayers`, `IPreviewLayers`) instead of V-number suffixes.
- Share preview selection with the map: the select tool and native attribute table select Data rows, and Data rows select native preview features. DEM tile footprints now use the selectable native preview layer. Requires GUI SDK 1.8.
- Require SDK 1.7 and automatically add completed USGS observations as native time-series layers, with retained station geometry and provenance.
- Keep native import cancellable and bound to the originating model; report saved files separately from layer publication.
- Detect conflicting duplicate observations before CSV deduplication and preserve their raw responses.

### Changed

- Keep all filtered monitoring-location dots visible independently of row selection,
  with station labels and inspection-only retention after viewport changes.
- Require GUI SDK 1.7 lifecycle/view/activity, native time-series import and shared
  progress services, with exact per-open model/load ownership.
- Fence asynchronous preview publication and export against runtime boundary changes and pending native revisions.
- Keep unchanged reviews across delivered unrelated playback, layer presentation and utility-focus changes.

### Added

- **Clear preview** removes DEM footprints or temporary USGS site layers and stops
  pending preview work while retaining saved downloads and imported layers.
- Shared status-bar progress and timestamped native Logs for previews, downloads,
  processing, imports and exports, with stages and completion, failure or cancellation
  outcomes. Byte updates do not create a log entry for every packet.

- Actual USGS daily/continuous observation downloads with an inclusive date range,
  measurement selection, CSV/raw responses and provenance.
- Streamed DEM GeoTIFF downloads and cancellable mosaic/crop/mask processing for
  the exact reviewed viewport or loaded polygon, including holes and multiple parts.
- A simpler source-specific download flow with optional details and advanced controls.

- Embedded, theme-aware gage and DEM catalog icons for menu and ribbon commands.

- Session-only USGS preview feature layers with native attribute tables, queries,
  selection, styling and labels; temporary layers stay out of project saves.

- Complete saved-property inspection for the current monitoring location and local
  text, exact-value, numeric and missing-value filters synchronized with the map.
- Canonical source repository, citation/homepage metadata and runtime project link at
  [HydroCouple/hydrocouple.gui.data](https://github.com/HydroCouple/hydrocouple.gui.data).

- Independently built Qt plugin using the installed GUI SDK (initially 1.1; now 1.7).
- Data ribbon, catalog-preview dock and preview-limit preferences.
- Offline public-SDK preview lifecycle, stale-completion and invalidation acceptance tests.
- USGS monitoring-site and National Map elevation-footprint previews using the
  current viewport or an exact loaded boundary polygon, preserving holes and parts.
- Filtered catalog overlays and explicit selected-record GeoJSON export with review provenance.
- Project-local catalog cache, offline saved-response review and cancellation.
- Offline catalog/geometry tests and Doxygen source/API documentation.
- GPL-3.0-or-later licensing matching the GUI.
- GUI-aligned documentation theme and repository contribution, security,
  privacy and contributor-agreement conventions.

### Scope

Automatic assignment of downloaded observations to model objects remains a
subsequent work package. Downloaded native collections preserve original units and
time representations and can be plotted immediately. Preparing and assigning
observations as model inputs uses the GUI's explicit **Use in model** workflow.

### Qualification

Requires GUI SDK 1.12 or a compatible later 1.x API. Qualified on macOS (Apple
silicon) in SWMMVis built from `swmm6_gui` with GUI SDK 1.13 and Qt 6.9.3: all
seven offline tests pass, and DEM preview and download were exercised in the
application. Linux CI builds the plugin against the GUI SDK and runs the offline
tests. Windows and Linux acceptance inside the GUI, and qualification against a
complete GUI and engine kit, have not been performed.
