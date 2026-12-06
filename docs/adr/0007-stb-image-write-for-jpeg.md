# 7. Save JPEG files with stb_image_write

## Context

The client's screening room only opens JPEG files, so `make run` must write a JPEG. JPEG compression (colour conversion, DCT, Huffman coding) is too much work to write ourselves, so we use a library.

We keep the criteria of ADR 5 (LodePNG): a licence that fits an open-source project; nothing to install, so the dev container stays as it is; CMake can download it; a small interface; alive and widely used.

Alternatives:

- LodePNG, which we already use: it only writes PNG.
- libjpeg-turbo: the reference library, and the fastest, but a large C library that we would have to install in the dev container or build ourselves.
- TooJpeg: one small C++ file, zlib licence, but much less used and less maintained.
- Writing our own encoder: no dependency, but weeks of work and a source of bugs.

## Decision

We use `stb_image_write` from the stb collection (public domain or MIT): one header, nothing to install. It was already a "fair choice" in our PNG comparison. CMake fetches the stb repository with `FetchContent`, pinned to commit `6b5799bae8a1fe3792691ef4b72ae26434c3e799`, because the project has no release tags.

Only `src/io/jpeg_saver.cpp` uses it, behind the `ImageSaver` interface, with a quality of 90. The tests use `stb_image`, from the same repository, to read the JPEG back.

## Status

Proposed

## Consequences

- A new format is one new class, `JpegSaver`: no existing saver or rendering code changes.
- Nothing to install, and the tests can check the written file with the same library family.
- It is a C interface with raw pointers (`unsigned char*`), unlike LodePNG; we keep it inside `jpeg_saver.cpp`.
- We now have two image libraries (LodePNG and stb). `PngSaver` is still available.
- JPEG loses a little quality: pixels read back are close to, not equal to, what we rendered.
- Pinning a commit means we update it by hand.
