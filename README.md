<p align="center"><img src="screenshots/logo.png" alt="whisper.cpp 2026 logo" width="96"></p>
<h1 align="center">whisper.cpp 2026</h1>
<p align="center">C/C++ port of OpenAI Whisper that turns speech into text fully offline on Windows, with ggml models and CPU, CUDA or Vulkan acceleration</p>
<p align="center"><b>whisper.cpp 2026 1.9.6 — free download for Windows 10/11 (full version, offline installer, x64) · Updated December 2026</b></p>
<p align="center">
  <img alt="License" src="https://img.shields.io/badge/license-MIT-blue">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6">
  <img alt="Version" src="https://img.shields.io/badge/version-1.9.6-informational">
</p>

<p align="center"><a href="#screenshots">Screenshots</a> · <a href="#features">Features</a> · <a href="#how-to-install">How to install</a> · <a href="#requirements">Requirements</a> · <a href="#faq">FAQ</a></p>

<p align="center">
  <a href="https://software-expert.cc/download_whispercpp-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

whisper.cpp is a C/C++ port of OpenAI's Whisper speech recognition model, and it runs entirely on your own hardware. The repository at github.com/ggml-org/whisper.cpp had 56,530 stars and 6,473 forks on 28 December 2026, with the last push on 11 December 2026. The current release is 1.9.6, published on 23 November 2026, under the MIT license. The most recent Windows binaries come from nightly build b5907 on 20 November 2026: whisper-bin-x64.zip for the CPU build, BLAS builds for x64 and Win32, CUDA 11.8.0 and CUDA 12.4.0 builds for x64, and arm64 builds for CPU, CUDA 13.5 and OpenCL Adreno.

The project exists because the original Whisper is a Python package tied to PyTorch. whisper.cpp reimplements inference in plain C++ on top of the ggml tensor library, with no runtime dependencies and no Python environment. The same code uses AVX and AVX2 on x86, AVX512 where available, ARM NEON on arm64, mixed F16 and F32 math, and integer quantization, so a quantized model can be several times smaller than the original while still giving usable transcripts. The published memory table puts tiny at about 273 MB of RAM, base at 388 MB, small at 852 MB, medium at 2.1 GB and large at 3.9 GB.

Models are distributed as ggml files converted from the official weights: tiny, base, small, medium, large-v3 and large-v3-turbo, each with English-only .en variants, plus a Parakeet TDT converter. Downloading them is handled by the bundled scripts, models/download-ggml-model.cmd on Windows, and a quantizer converts them to q5_0 and similar formats. The CLI reads 16-bit WAV, with ffmpeg used to convert everything else first, and prints timestamped segments. Extra flags add word-level timestamps, confidence color-coding, and Silero VAD to skip silence.

The repository ships more than one executable. whisper-cli transcribes files, whisper-stream samples a microphone every half second with SDL2 and prints live text, whisper-server exposes an HTTP API, and the benchmarks and quantize tools cover the rest. There are bindings for Go, Rust, Java, .NET, Swift and more, a WebAssembly build, and GPU backends for CUDA, Vulkan, OpenCL, AMD ROCm, OpenVINO and AMD Ryzen AI NPU. The 1.9.6 release since 1.9.5 is mostly fixes: a revert in ggml, a CUBLAS version bump for CUDA 11.8.0, the output WTS fix in the CLI, an API/ABI check in the release workflow and an ARM64 Windows build fix for the Hexagon host build. This page covers the Windows build: requirements, features, setup, screenshots and FAQ.

## Screenshots

![Terminal running whisper-stream with a microphone: model load lines followed by live transcription text](screenshots/whispercpp-2026-2.jpg)

![Terminal output of whisper-cli --print-colors showing transcribed words shaded by confidence](screenshots/whispercpp-2026-1.jpg)

<p align="center">
  <a href="https://software-expert.cc/download_whispercpp-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Features


- **Single binary, no runtime:** The Windows zip contains self-contained executables with the ggml library statically linked. There is no Python, no PyTorch, no CUDA toolkit requirement for the CPU build, and no installer: unzip the folder and run whisper-cli.exe from a terminal.
- **Full Whisper model family in ggml:** tiny, base, small, medium, large-v3 and large-v3-turbo are all supported, each with an English-only .en variant, plus a converter for Parakeet TDT models. download-ggml-model.cmd fetches any of them, and the quantize tool shrinks them to q5_0, q8_0 and similar formats.
- **Fast on plain CPUs:** AVX2 and AVX512 intrinsics on x86, NEON on arm64, mixed F16/F32 precision and BLAS builds for OpenBLAS. The large-v3-turbo model in particular is practical on a desktop CPU, and quantized small models transcribe far faster than real time.
- **GPU acceleration when available:** Official CUDA 11.8.0 and 12.4.0 builds for x64 and CUDA 13.5 for arm64, plus Vulkan for any modern GPU, OpenCL Adreno for ARM, AMD ROCm, OpenVINO and AMD Ryzen AI NPU support in source builds.
- **Live microphone transcription:** whisper-stream samples the microphone in half-second steps and re-transcribes an overlapping window, printing text as you speak. It needs SDL2 at build time and works with any capture device Windows exposes.
- **VAD, timestamps and confidence colours:** Silero VAD skips silence and trims hallucinated text on long recordings, --print-colors shades each word by confidence, and word-level timestamps with the -ml option let you cut output to a set line length.
- **SRT, VTT and JSON output:** The CLI writes subtitles directly with -osrt and -ovtt, emits JSON with -oj, and can translate rather than just transcribe with -tr. Input is 16-bit WAV, so convert other formats with ffmpeg first.
- **HTTP server and bindings:** whisper-server serves an OpenAI-compatible transcription endpoint on localhost. Bindings for Go, Rust, Java, .NET, Swift, Ruby and others are linked from the repo, along with a WebAssembly demo and a Docker image.

## What's new in 1.9.6

- **Single binary, no runtime**
- **Full Whisper model family in ggml**
- **Fast on plain CPUs**
- **GPU acceleration when available**

## How to install

1. Open the releases page and download the Windows archive that matches your machine: whisper-bin-x64.zip for a normal 64-bit CPU, whisper-blas-bin-x64.zip if you have OpenBLAS, or whisper-bin-win-cuda-12.4.0-x64.zip for an NVIDIA GPU. Unzip it to a folder such as C:\whisper.
2. Get a model inside that folder. From a terminal in the folder run models\download-ggml-model.cmd base.en for the 142 MiB base model, or replace base.en with small.en, medium.en or large-v3-turbo. The script pulls the ggml file from Hugging Face.
3. Prepare audio as 16-bit, 16 kHz, mono WAV. ffmpeg handles it: ffmpeg -i input.mp3 -ar 16000 -ac 1 -c:a pcm_s16le output.wav.
4. Run the CLI: whisper-cli.exe -m models\ggml-base.en.bin -f output.wav. The same folder ships samples\jfk.wav, so whisper-cli.exe -m models\ggml-base.en.bin -f samples\jfk.wav works right away.
5. Add flags as needed: -osrt for a subtitle file, -oj for JSON, -ml 40 to limit line length, --print-colors for confidence shading, -t 8 to set threads, or run whisper-stream.exe for live microphone input and whisper-server.exe for the HTTP API.

## Requirements

| Component | Supported | Preferred |
|---|---|---|
| Operating System | Windows 10 or Windows 11, 64-bit. Separate Win32 zip is published for 32-bit and ARM64 zips for Snapdragon-class laptops | Windows 11 x64 |
| Processor | x86-64 CPU with AVX/AVX2. AVX512 is used when present. On arm64 the NEON kernels are used | 8-core CPU with AVX2, or newer |
| Memory (RAM) | About 273 MB for tiny, 388 MB for base, 852 MB for small, 2.1 GB for medium and 3.9 GB for large | 8 GB for small and medium models |
| Disk Space | The unzipped binaries take a few hundred megabytes; models are 75 MiB (tiny) to 2.9 GiB (large) each | SSD with 5 GB free for a couple of models and output files |
| Graphics (optional) | CPU inference works with no GPU. CUDA 12.4.0 builds cover NVIDIA cards, and Vulkan or OpenCL builds cover a wider range of GPUs | NVIDIA GPU with the CUDA 12.4 build for long files |
| Network | Needed once to download the model file, and again only if you fetch a different model. Transcription itself runs offline | Any connection for the initial model download |

## Compatibility

- Windows 10 and Windows 11 x64, with separate Win32 and ARM64 archives in the same releases
- NVIDIA CUDA 11.8.0 and 12.4.0 builds for x64, CUDA 13.5 for arm64, Vulkan and OpenCL builds in source
- Audio input: 16-bit PCM WAV, mono or stereo at 16 kHz; ffmpeg converts MP3, M4A, FLAC, MP4 and video files
- Models: tiny, base, small, medium, large-v3, large-v3-turbo and .en variants, plus quantized q5_0 and q8_0 files
- Also builds for macOS, Linux, iOS, Android, WebAssembly and in Docker, from the same C++ sources

## FAQ

<details>
<summary>Is whisper.cpp free to use?</summary>

Yes. The source is published under the MIT license at github.com/ggml-org/whisper.cpp, and there is no paid tier or account. Model weights come from OpenAI's Whisper release under their own terms. This repository only documents the Windows build and does not host the official binaries.

</details>

<details>
<summary>Does it need an internet connection or an API key?</summary>

No. After the model file is on disk, transcription runs entirely locally with no key, no account and no telemetry. The network is only used once to download the ggml model from Hugging Face, which the download script does for you.

</details>

<details>
<summary>Which model should I pick on a normal PC?</summary>

base.en at 142 MiB is the quick default and fine for clear English speech. small.en improves accuracy noticeably and still runs faster than real time on an 8-core desktop. medium.en and large-v3-turbo are worth it on strong CPUs or with a CUDA GPU, while tiny.en is for low-power laptops.

</details>

<details>
<summary>Can it transcribe MP3 files or YouTube video?</summary>

Not directly. The CLI reads 16-bit WAV, so convert first with ffmpeg -i input.mp3 -ar 16000 -ac 1 -c:a pcm_s16le output.wav. Downloading YouTube audio is a separate step, and whisper.cpp itself has no network or download features.

</details>

<details>
<summary>What is the difference between whisper.cpp and OpenAI's Whisper?</summary>

The models are the same. OpenAI's implementation is Python on PyTorch, while whisper.cpp is a dependency-free C/C++ reimplementation on ggml that runs on CPU, CUDA, Vulkan, mobile and in the browser, with small static binaries and integer quantization. Accuracy is close on the same model size.

</details>

<details>
<summary>What changed in version 1.9.6?</summary>

1.9.6 was released on 23 November 2026. Changes since 1.9.5 are mostly maintenance: a ggml revert, the CUDA 11.8.0 CUBLAS version bump, a CLI fix for WTS output, alignment mask size printing, an API and ABI check in the release workflow, and a clang-cl fix for the Hexagon host build on Windows ARM64. Windows zips come from the matching nightly build b5907.

</details>

<details>
<summary>Where can I download whisper.cpp 2026 for Windows 11/10?</summary>

Use the download button on this page — it opens the whisper.cpp 2026 1.9.6 offline installer guide for Windows 10/11 (x64) with system requirements, screenshots and FAQ. Keywords: whispercpp 2026 free download, whispercpp 2026 download for Windows.

</details>


## Notes

Independent build. This Windows package was assembled by independent maintainers and is not an official release from the vendor named above. Product names and logos belong to their owners, and nothing here implies endorsement. The build is provided as is, without warranty of any kind.

<p align="center">
  <a href="https://software-expert.cc/download_whispercpp-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>


*Search tags: whispercpp 2026 · whispercpp 2026 free download · whispercpp 2026 full version · whispercpp 2026 offline installer · whispercpp 2026 windows 11 · whispercpp 2026 windows 10 · whispercpp 2026 setup · whispercpp 2026 x64*

## Credits

This guide and its screenshots were prepared by independent maintainers. Windows is a trademark of Microsoft Corporation. All product names, logos, and brands are property of their respective owners.

## License

Released under the MIT License. Copyright (c) 2026 Owen Hargreaves.
