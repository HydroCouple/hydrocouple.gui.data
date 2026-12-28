# Releasing openswmm.gui.data

The first release was 0.1.0, as source only. Releases from 0.2.0 carry packages. It is hosted at
[HydroCouple/hydrocouple.gui.data](https://github.com/HydroCouple/hydrocouple.gui.data).

Pushing a version tag, such as `v0.2.0`, runs `.github/workflows/release.yml`. It builds and tests
the three extensions on four platforms with SWMMVis's extension release workflow, and drafts a
release with a package for each platform, a manifest for each extension and `SHA256SUMS`. Publish
the draft as a normal release marked **Latest**: the HydroCouple Registry reads that one and picks
up later versions by itself. The two SWMMVis commits in the workflow name the SDK the packages are
built for. Move them when SWMMVis changes its Qt or compiler.

## Prepare a release

1. Review [CONTRIBUTING](CONTRIBUTING.md), the [Individual CLA](CLA.md), and any
   applicable [Corporate CLA](CCLA.md). Verify agreement records; never infer
   that a signature in another repository covers this one.
2. Confirm the supported GUI SDK, compiler, architecture and Qt kit. Use the
   installed SDK package and normal project dependency prefixes. Publish any
   required GUI SDK changes before expecting this repository's CI to pass.
3. Build the plugin and run `ctest --test-dir build --output-on-failure` with
   offline catalog fixtures. Exercise it inside the matching GUI on every
   supported operating system, including preview invalidation, holes/parts,
   selection/export, cancellation, offline policy, and clean shutdown.
4. Run `cd docs` and `doxygen Doxyfile`; verify zero warnings, navigation,
   copied assets, code/reference links and light/dark styling. The generated
   site is `docs/html/`. Theme assets copied from the GUI retain upstream notices.
5. Keep the project version in `CMakeLists.txt`, `vcpkg.json`, `docs/Doxyfile`, and `CITATION.cff` aligned.
   Summarize the shipped behavior and qualification limits in [CHANGELOG](CHANGELOG.md).
   `cliff.toml` supports the same Conventional Commits/git-cliff grouping as the GUI.
6. Review [LICENSE](LICENSE), [NOTICE](NOTICE), [AUTHORS](AUTHORS.md),
   [SECURITY](SECURITY.md), and [PRIVACY](PRIVACY.md). Include license and third-party
   notices with binary distributions, together with the matching source and
   other material required by the applicable licenses.
7. Exclude build outputs, local plans, verification evidence, settings and cache
   data. No user model or private site/boundary data belongs in a release bundle.
8. Have the Technical Manager review release artifacts, sign/tag the approved
   version, and publish using the project's agreed release process. Record the
   release/archive URLs and archival identifiers only after they exist.

## Repository workflows

The included workflows validate documentation, build the installed-SDK consumer
and offline catalog/preview lifecycle tests on Linux, and provide CodeQL/Scorecard
scaffolding. Workflow files do not establish a passing GitHub run: check Actions
results for the published revision. These workflows do not configure branch
protection or a CLA bot.

The C++ workflow stages the SDK from the GUI reference `swmm6_gui` by default;
manual runs can choose another ref. That ref must already supply SDK 1.14. A
SDK-only package identifies the public Qt boundary but does not qualify a binary
against a complete GUI/engine kit. Full GUI and Windows/macOS acceptance remain
release gates.

Documentation is uploaded as a review artifact. Publishing it requires a separate,
explicitly configured deployment. Scorecard results are kept as workflow artifacts;
public Scorecard publication is disabled.
