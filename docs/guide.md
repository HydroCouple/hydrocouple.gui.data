# Data tools: live rainfall evaluation, previews and downloads

## Live NOAA Atlas 14 and design storms

Expand **Data sources → Precipitation** in the Analysis Toolbox. **NOAA
precipitation frequency…** and **Design storm builder…** each open their own dock,
and share only the accepted in-memory NOAA response. They also appear in the
Precipitation group when optional Data ribbon placement is enabled.

Each rainfall tool separates its scrollable inputs from its chart/value tabs with
a vertical splitter. Drag the horizontal divider to give either section more
room. Expanding **NOAA query options** or **Apply selected storm to model** keeps
the dock in place; scroll the inputs to reach the expanded controls. Switching
chart tabs, resizing, floating or docking the panel retains the current live
response and comparison candidates.

1. Enter latitude/longitude or use an authored model gage with a known geographic
   location. Choose PDS/AMS and display units, then **Fetch / Refresh NOAA**.
2. Inspect the exact accepted coordinate/time, duration-by-frequency table and
   DDF/IDF charts. Choose the estimate or its lower/upper uncertainty bound.
3. In the storm builder, choose a qualified distribution and frequency or manual
   total depth, duration and fixed recording interval. The interval must divide
   the duration evenly. Select NOAA temporal region/area and **Fetch patterns**
   when using that method; the product remains in memory.
4. **Generate / compare** adds a candidate to the bounded comparison list. View
   intensity, cumulative depth or normalized cumulative curves, and the sample
   table. The selected candidate shows its total and method parameters. Custom
   curves accept normalized cumulative-time/depth pairs; invalid curves are
   refused. Changing an input requires generating a reviewed candidate again.
5. Expand the model target controls. Review the selected candidate, model
   wall-clock start, new series name and new/existing gage. **Apply to model…**
   converts to the engine's verified rainfall units and creates/binds the series
   in one undoable edit, with compact source/method metadata. Existing time-series
   names are refused, so a new evaluation cannot silently replace forcing.
6. When the project keeps history (it has a first revision), the target controls
   also offer **Apply in a new scenario**, checked, with a scenario name such as
   "Design storm, 100-year, 24 h". Apply then creates that scenario at the
   current revision, switches to it, applies the storm there and commits it as
   one revision whose message names the design storm builder. The model is not
   reloaded. With uncommitted changes nothing changes and the tool asks you to
   commit or park them first. Clear the option to edit the working copy instead.

Fetch and evaluation create no NOAA files, disk cache, persistent layer or model
changes. Clear releases accepted response data and comparison candidates. A late
or canceled request cannot restore a cleared response. A failed new request
never relabels an older response as current. Offline policy prevents a live fetch;
there is no NOAA disk-cache fallback.

Saving the model retains only the applied rainfall samples and compact citation/
method details, so an already applied storm runs and reopens without NOAA access.
Refreshing NOAA is a new evaluation and does not update model forcing by itself.
Run History, Results/Messages, the status bar and native Logs report stages,
start/finish time, duration and cancellation without storing raw response bodies.

See [Rainfall methods and numerical reference](rainfall-methods.md) for the
qualified curve families, source resolutions, interpolation and fitting rules.

## USGS and elevation downloads

Open a georeferenced model, click **Analysis Toolbox** on the **View** ribbon, and
expand **Data sources → Download data**. Choose **USGS time series…** or
**Elevation raster…** to open that tool's dockable panel. The command palette also
provides both commands.

The Data plugin starts with **Toolbox only** ribbon placement. Open **Preferences → Extensions — Data sources → Ribbon placement** to choose **Shared Data tab** or **Separate Data tab**.
The shared tab hosts command groups from multiple plugins. Apply changes to update
the ribbon immediately. Each panel can float or dock beside Layers. Reopening a
tool raises its existing panel with its current inputs, preview and work. A
monitoring-gage icon identifies USGS sites; an elevation/raster icon identifies
DEM product footprints. Both icons adapt to the application palette and menu or
ribbon scale. They are generic workflow symbols, rather than agency logos.

1. Choose **Current viewport** or **Loaded boundary polygon**. Polygon mode
   lists loaded feature layers and their feature IDs/names. The checkbox limits
   the list to selected boundary features. Up to 5000 boundary choices are shown.
2. Choose the elevation product when previewing terrain.
3. Select **Preview** to request catalog metadata. The request uses the area's
   envelope; results are then intersected with the actual polygon, preserving
   holes and multiple parts. No terrain payload is downloaded by a preview.
4. Monitoring locations appear in a temporary **USGS gages (preview)** feature
   layer, as dots with their catalog names beside them.
   All results matching the local filter stay visible when table rows are selected.
   Source IDs remain stable when sorting.
5. Select the catalog rows to download. The small search box filters the returned
   sites or tiles. Open **Details and advanced options** when you need property-specific
   comparisons, the complete saved-attribute table, cached responses or metadata export.
6. For USGS, choose the measurement, daily or continuous values, and the inclusive
   start/end dates. The dates are limited to the selected sites' published record.
   Choose **Download selected observations…** and an output folder.
7. For terrain, choose **Download selected raster tiles…** and an output folder.
   The plugin downloads the selected source GeoTIFFs, then creates a mosaic cropped
   and masked to the reviewed area, preserving polygon holes and multiple parts.
   The completed derived DEM is added to the original ready model when it remains current.

Choose **Clear preview**, beside **Preview**, to remove elevation footprints or
the temporary USGS site layer and clear the catalog rows and details. It can
also stop a preview that is still fetching or parsing: a late response cannot
restore the cleared graphics. It does not delete saved downloads, imported Time
Series collections or loaded rasters. The control is disabled while a payload
download or native collection import is active; use **Cancel** to stop that work
before clearing the preview.

**Save selected sites/footprints as a map layer** under the advanced options is a
separate metadata export. It writes GeoJSON under the project's
`data/external/preview-layers/`, retaining the reviewed area, intended catalog
query, actual response origin and original properties. It does not download observations
or elevation pixels. Only selected rows still visible in the filter are used by
metadata exports and payload downloads.

Each panel has a fixed provider and its own preview, selection, date controls,
cancellation and active run. Clearing DEM footprints preserves the gage preview
and selected gages; clearing gages preserves DEM footprints. Closing a tool panel
hides it while active work continues. Use **Cancel** to request cancellation.

Changing the chosen area controls clears that tool's review. The area
is frozen when you choose **Preview**: panning, zooming, resizing the map or
changing its CRS afterwards keeps the rows, their map selection, **Download** and
feature export. Preview again to search the new view. The feature export uses the
frozen reviewed geometry and selected IDs.

## Temporary preview feature layer

The USGS site and DEM tile previews are normal feature layers for map inspection:
use the layer's ordinary controls to open its attribute table, query or select
monitoring locations or tiles, and change its point, polygon or label styling. It is temporary and is omitted
from project saves. Closing the model or clearing the Data preview removes it. Explicitly
save features when a persistent project layer is needed; previewing still fetches
catalog metadata only.

Selection is shared between the preview layer and the Data dock. Picking sites
or tiles with the map **Select** tool, a rubber band or the layer's attribute
table selects the matching Data rows; selecting Data rows selects them on the map
and in the attribute table. An empty-space **Select** click clears both. The
advanced **Save selected sites as a map layer** action saves the selected, visible
Data catalog rows. A native query may further restrict what the map shows
without narrowing the Data table. Sorting Data rows preserves the native preview's
query and styling when the displayed population is unchanged. Changing the
Data-filtered population replaces the preview, resets its native query and
styling, and carries the still-visible row selection into the new layer.

USGS preview-layer updates remain observable through the GUI's usual layer events.
The Data dock briefly disables its save and download actions while the update's
detailed source notifications are reconciled; a row-driven map selection is such
an update. Publishing a temporary layer does not itself grant
authority to save under a changed area or boundary. Both USGS points and elevation
footprints use independent native temporary feature layers with separate runtime
attachment identities.

## Finding tools with tags

Use the toolbox's search field to search tool names, descriptions, folder paths
and tags. Open **Tags** and check one or more tags to filter the tree graphically.
Selected tags appear as removable chips. Each extra checked tag narrows the
results; **Clear filters** restores the complete tool tree.

Both Data tools have **Download** and **USGS** tags. The observation tool also has
**Streamgages** and **Time series**, while elevation has **Elevation** and **Raster**.
These tool filters choose a workflow. The catalog filters inside each workflow
choose returned locations or footprints for preview and download.

## Inspecting and filtering saved attributes

The attribute selector lists the exact saved property names present in the returned
records, plus `catalogue_id` and `catalogue_title`. Choose **All attributes** to
search any saved value, or one property to restrict the comparison. The inspector
follows the current table location and clears when that location is filtered out.

| Comparison | Meaning |
| --- | --- |
| Contains | Literal, case-insensitive text search; an empty value shows all records |
| Equals | Case-insensitive equality of the displayed saved value |
| At least / At most | Inclusive numeric comparison; numeric source strings are accepted, invalid or non-finite numbers do not match |
| Has value | The chosen property exists and is not JSON null |
| Is missing | The chosen property is absent or JSON null |

Nested arrays and objects are shown as JSON and can be searched as plain text.
Text is not interpreted as a regular expression or executable expression. Filters
operate only on the already returned, exact-area catalog records: they neither
fetch additional locations nor change the reviewed query. Filtering is also
available on a retained viewport preview that lost its authority, for example to a
pending model change, but cannot restore its permission to export. A fresh preview
must establish that permission again.

## Observation files and download period

The USGS period includes both chosen dates. Requests use the modern OGC daily or
continuous collections, a selected monitoring-location identity and the selected
five-digit parameter code. Daily dates and continuous timestamps, including their
original UTC offsets, are preserved in output. Daily values may include several
statistic IDs; their IDs and time-series IDs distinguish those observations.

Selecting sites looks up their published record for the chosen measurement and
daily or continuous values (USGS `time-series-metadata`). Both dates are then
limited to the union of the records: the earliest first day to the latest last day
among the selected sites, in UTC days like the requests. A chosen period is pulled
inside that range; one entirely outside it becomes the record's last 30 days. The
note below the dates names the range and how many selected sites have a record.
Changing the selection, measurement or interval removes the limits until the new
lookup completes. The lookup is advisory: if it fails, or more than 500 sites are
selected, the dates stay unlimited, and Download never waits for it.

A fresh subfolder is created for each transfer; existing files are never overwritten.
Observation CSV files retain values, units, qualifiers, approval status, location,
parameter and time-series identities, with the full source properties available
alongside the tabular values. Raw response pages and a provenance manifest retain
the query, requested period and reviewed area. Missing observations are not replaced
with zeros. A location may have no observations for a chosen measurement or period.
Successful nonempty downloads also write `timeseries-import.json`. Its versioned,
source-neutral column mappings retain each source series/statistic, the reviewed
station geometry and full station attributes. The GUI imports the complete
collection into `series.gpkg` and automatically adds a persistent **Time Series**
layer. The import is cancellable; raw CSV/JSON files remain available if canceled.
A failed or partial transfer creates no automatic collection. Empty periods create
no empty layer; all-null series remain visible with their missing samples.

Right-click a layer or series to plot or inspect observations. Located stations
also support map picking; unlocated series remain usable from the layer tree.
**Use in model…** explicitly prepares a model-owned copy with reviewed units,
time conventions and missing-value policy. Downloading and plotting do not change
model forcing. Published native layers survive plugin removal and project reopening.
Conflicting duplicate samples stop import rather than silently retaining the first.
The output does not apply implicit unit/timezone conversion.

Transfers allow up to 100 selected records per run, 256 pages and 200,000
observations per site. Each response page is bounded to 20 MiB and raw data for
one site to 256 MiB. A source raster tile is bounded to 2 GiB. A limit failure
asks for a smaller selection or shorter period; it never reports truncated data
as a complete download.

Transfers follow pagination, host HTTPS/offline policy and cancellation. The
progress message reports the current stage; **Cancel** appears only during pending
work. A failure or cancellation does not publish a partially written data file;
the transfer result identifies any already completed files.

## Shared progress and activity messages

Preview requests, cached or saved catalog review, observation/raster downloads,
and native collection import use the GUI's shared status bar. An unknown response
size appears as a busy indicator; measured work uses a percentage and stage
message. A running simulation or project-opening operation has priority in that
bar. Data work remains tracked while another operation is displayed, and resumes
its place when that operation finishes. Concurrent extension operations share a
summary based on the slowest known progress, or busy while any total is unknown.

Open the application's **Logs** panel for stage changes, clear/export actions and
terminal success, failure or cancellation. Messages identify the Data extension
and are also retained in its **Output** tab. A saved download is distinct from
successful map publication: **Saved, not added** identifies retained assets when
the original model is no longer available for import. Canceling or clearing one
operation does not erase another operation's status. Use the Data dock's
**Cancel** control for pending Data work.

## Analysis results and messages

Expand **Results and messages** in a tool panel, then choose the **Results** or
**Messages** tab to review its latest execution or choose an earlier run. The toolbox's **History** tab lists runs across tools.
Each entry shows its action, start timestamp, end timestamp after settlement,
elapsed time, current stage or outcome, and reviewed input summary. The parent
Download entry spans network transfer, processing and native layer import.

Results include catalog counts, temporary preview layers, completed observation
and raster files, manifests, and successfully attached native layers. Select a
layer result to show it in Layers while that exact attachment is available.
Select a completed file to reveal it in its folder. A cleared preview, detached
layer or missing file keeps its description and shows its navigation as unavailable.
**Saved, not added** explains when completed data remains on disk but the original
model could not accept a new layer.

Messages have timestamps and severities and are also sent to the ordinary plugin
Output and application Message Logs. Each run has its own cancellation control;
canceling one download leaves the other tool's work running. A cancellation
request awaits the active stage's settlement, including native import.

History stays in memory for the current application session, retaining up to 100
finished runs per window and 1,000 messages per run. Active runs remain until
settled. Removing history leaves downloaded files and attached native layers in
place. The download manifests and completed files persist across GUI restarts.

## Elevation raster files

The selected National Map products are downloaded as original GeoTIFF tiles. A
GDAL processing job mosaics them and uses the exact reviewed WGS84 polygon as
a cutline. The derived `area-dem.tif` uses Float32 values and NaN NoData outside
the area and inside holes; a legitimate zero elevation remains valid. Original
tiles, the cutline and the manifest remain beside the result for review. No
vertical-unit conversion is inferred. Check source units before using the DEM
for model elevations. Downloads can be large because complete selected source
tiles are retrieved before cropping.

A server response must pass HTTP and raster validation before being accepted as
a tile. Only complete, validated derived rasters are offered to the original
model's map; saved files remain available if that model has closed.

## Typed review ownership and invalidation

This package requires the installed GUI SDK **1.14**, its typed lifecycle,
view/activity and native observation-import services, and its separately
discoverable `IToolbox`, `IToolRuns`, `IToolPreviews`, `ISharedRibbon`, `IProgress`,
`IPreviewLayers` and `IScenarioService` capabilities. Tool panels share provider-independent workflow
code while keeping their editable state, preview attachments, worker attribution
and cancellation independent. A review belongs to an exact Ready **open session**
and load generation. Two open models may share a saved project UUID; switching
between them never transfers a review. Focusing a utility document keeps the
existing model context. Closing, failed loading or replacing that context stops
pending work and clears its review.

Returning from a utility tab preserves the same model's catalog selection and
download controls. Viewport notifications (pan, zoom, dock or ribbon resizes, canvas
CRS) never replace the preview layer, cancel work or revoke a review in either area
mode: the reviewed area is the one frozen at Preview.
Selecting catalog rows while an unchanged
source has a queued revision temporarily disables write actions; qualified
notification delivery restores them. A relevant source change still clears the
review, even if its current geometry happens to match the earlier snapshot.

| Native change | Current viewport review | Loaded polygon review |
| --- | --- | --- |
| View extent, canvas CRS or resize | Keep; the area frozen at Preview stays reviewed | Keep when the chosen polygon is unchanged |
| Chosen boundary geometry, source, CRS, filter, selection or field schema | Not a viewport input | Clear and refresh boundary choices |
| Chosen boundary title, visibility or other source metadata | Not a viewport input | Conservatively clear and refresh choices |
| Chosen attachment removal or detach/reattach, even with the same native ID | Keep the viewport review | Clear; the replacement has a new runtime identity |
| Unrelated layer addition/removal/change | Refresh choices; keep the area | Refresh choices; keep the unchanged chosen attachment |
| Layer style/order, result variable/playback, dock/command or utility focus | Keep | Keep |
| Local attribute filter or table sorting/selection | Keep; supply filtered records to the map | Keep; supply filtered records to the map |
| Preview-layer selection from the select tool, attribute table or Data rows | Keep; mirror rows and map, writes wait for detailed evidence | Keep; mirror rows and map, writes wait for detailed evidence |
| Model context/load replacement or closure | Clear and cancel | Clear and cancel |

The plugin subscribes before its initial snapshot. It keeps a separate adoption
cutoff for each explicit review, so a queued change that happened before the
review began cannot clear the new review. Exact geometry, feature eligibility,
attachment identity, available source/filter/CRS metadata and the complete selected
FID fingerprint are checked again before adopting new results, caching,
retrying or exporting. A retained display that lost its authority may remain
visible, but never grants authority to those actions. Selected boundary IDs are read in bounded pages; holes and multipart
geometry remain exact.

Typed notifications arrive after native changes commit. An action that races an
undelivered model revision is therefore refused conservatively, even when the
current geometry appears unchanged: a source might have been replaced, or geometry
might have changed and changed back. This can require a fresh preview when an
unrelated change is still pending. Once irrelevant notifications have been delivered,
qualified detailed or unambiguous evidence can reconcile and preserve the review.
A posted callback alone does not prove dispatch is complete inside a nested event
loop; broad layer/model notices cannot establish that evidence. Preserved polygon
previews redraw after a safe viewport/CRS reconciliation. Retained viewport graphics
are redrawn in the current map CRS without making their old area current. A late reply or job completion
cannot restore an invalidated review or write its cache/export.

Payload transfers start only from a current review. Changing the source, chosen
area or model cancels pending transfers and native imports. Completed assets stay
on disk. Publication targets the original Ready session and load generation, never
a newly active model. If publication is unavailable, the panel reports **Saved,
not added** and the saved descriptor can be imported later. Assigning observations
to model gages or inflows remains an explicit **Use in model…** operation. Design
storms are a later package.

Network access follows the GUI's HTTPS/offline policy. Temporary service failures
(HTTP 429, 500, 502, 503 or 504, or a network timeout) are retried up to three times
after a short wait. The National Map catalogue answers 504 when a search takes longer
than 29 seconds, so a slow DEM preview may retry before it completes. A preview waits
up to 60 seconds for each catalog response. **Cancel** stops requests,
scheduled retries and parsing jobs. Catalog responses are bounded to 20 MiB;
preferences set a preview limit of 1–5000 records. A notice identifies further
server results instead of treating the first page as a complete national inventory.

Successful raw responses and request provenance remain under
`data/external/catalogues/`. **Use cached preview** requires the same source,
request and exact area, and works while offline. **Open saved catalog…** reviews
an explicitly selected recorded JSON response against the current area without
network access. Exports identify saved/cache inputs by path and preserve recorded request
metadata when available; an intended query is not represented as a fetched response.
Save the model in a project folder before caching or exporting.

TNM coverage rectangles describe catalog extents; they do not promise valid
elevation pixels everywhere within the rectangle. Areas crossing the date line
are refused in this revision so a preview cannot silently widen into a global query.

The live contract is based on the official
[USGS OGC API](https://api.waterdata.usgs.gov/docs/ogcapi/) and
[TNM catalog](https://tnmaccess.nationalmap.gov/api/v1/datasets).

@par License
OpenSWMM Data Sources uses GNU GPL version 3 or later (`GPL-3.0-or-later`),
matching the GUI. The full terms are in the repository’s LICENSE file.
