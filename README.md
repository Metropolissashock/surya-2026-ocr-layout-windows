<p align="center"><img src="screenshots/logo.png" alt="Surya 2026 logo" width="96"></p>
<h1 align="center">Surya 2026</h1>
<p align="center">689M vision-language model for document OCR, layout analysis, reading order and table recognition in 90+ languages, served locally through vLLM or llama.cpp</p>
<p align="center"><b>Surya 2026 0.24.1 — free download for Windows 10 and Windows 11 (full version, offline installer, x64)</b></p>
<p align="center">
  <img alt="License" src="https://img.shields.io/badge/license-Apache--2.0-blue">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-10%20%7C%2011-0078D6">
  <img alt="Version" src="https://img.shields.io/badge/version-0.24.1-informational">
</p>

<p align="center"><a href="#screenshots">Screenshots</a> · <a href="#features">Features</a> · <a href="#how-to-install">How to install</a> · <a href="#requirements">Requirements</a> · <a href="#faq">FAQ</a></p>

<p align="center">
  <a href="https://software-expert.cv/download_surya-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

Surya is the document OCR toolkit from Datalab at github.com/datalab-to/surya. On 31 December 2026 the repository showed 21,709 stars, 1,582 forks, 5 open issues and 12 open pull requests, was created on 10 January 2024, and the API reported the last push the same day. The default branch is master with 1,049 commits, 10 branches and 91 tags. Version 0.24.1 went to PyPI on 4 December 2026 as a py3-none-any wheel and needs Python 3.10 or newer. The code is Apache-2.0. The model weights are separate: they carry a modified OpenRAIL-M license, free for research, personal use and companies under 5 million dollars in funding or revenue, and not for products that compete with the Datalab API.

Since version 2.5 the whole pipeline is one 689M-parameter vision-language model built on the Qwen3.5 architecture. One call reads a page and returns HTML with layout labels attached, so OCR, layout detection, reading order and table recognition are no longer three models bolted together. Datalab reports 85.9 on OmniParseBench (83.8 text, 78.3 tables, 95.7 layout), 83.7 on olmOCR-bench and 74.9% on its own 91-language set, at 4.5 pages per second on one H100 at 192 DPI. Math comes back inside math tags as KaTeX-compatible LaTeX, and tables come back as HTML with colspan and rowspan for merged cells.

The surya-ocr package is a thin client. It has no torch dependency in the base install and instead starts an inference server on first use: a vLLM container on an NVIDIA GPU, or llama-server from llama.cpp on a CPU, which is the path that works on a normal Windows box. Weights download from Hugging Face on the first run, about 1.4 GB either way. The CLI ships four commands (surya_ocr, surya_layout, surya_table, surya_gui) and writes a results.json per input. This page is an independent reference for the Windows setup; the button above leads to our own download page.

## Screenshots

![datalab-to/surya repository page on GitHub with 21.7k stars, the OCR, layout analysis, reading order and table recognition description, the topic tags and the latest commit on master](screenshots/surya-2026-1.jpg)

![Annotated Surya layout output of a 1881 newspaper page with PageHeader and SectionHeader labels drawn over the scan](screenshots/surya-2026-2.jpg)

<p align="center">
  <a href="https://software-expert.cv/download_surya-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Features

- **One 689M model for the whole page:** Surya 2.5 runs layout, OCR and table recognition as a single vision-language pass. A full-page call returns blocks with labels, polygons and HTML, so the page, not a region, is the unit of work.
- **Scores that hold up:** 85.9 on OmniParseBench, with 83.8 on text, 78.3 on tables and 95.7 on layout, plus 83.7 on olmOCR-bench. Datalab says it is the highest result among open models under 1 billion parameters that it has scored.
- **Math inline as LaTeX:** Equations come back wrapped in math tags inside the same HTML as the surrounding prose, in KaTeX-compatible LaTeX. There is no separate LaTeX OCR pass to run or to reconcile.
- **Tables as real HTML:** surya_table returns table markup with thead, tbody, th and td, and uses colspan and rowspan for merged cells, which is the shape spreadsheet and RAG code expects.
- **Layout labels and reading order:** Eighteen layout classes, including Caption, Footnote, Equation, ListGroup, PageHeader, PageFooter, Picture, SectionHeader, Table, Text, Figure, Code, Form, TableOfContents, ChemicalBlock, Diagram, Bibliography and BlankPage, each with a reading order position and a token-count estimate.
- **90+ languages:** Datalab reports 74.9% on an internal benchmark covering 91 languages. The tokenizer and the prompts are the same for all of them, so a mixed-language PDF needs no per-language setting.
- **vLLM or llama.cpp, your choice:** On an NVIDIA GPU the client starts a vLLM container from vllm/vllm-openai:v0.25.1. On a CPU it starts llama-server. The SURYA_INFERENCE_BACKEND environment variable picks a backend explicitly, and an already running server can be reused.
- **CLI that writes JSON:** surya_ocr, surya_layout and surya_table each take an image, a PDF or a folder and write results.json keyed by file name. Flags include --images to save annotated pages, --page_range for PDF pages, --stdout for pipelines, --recursive for folders and --block_mode for per-block OCR.
- **surya_gui viewer:** surya_gui --port 8000 opens a local web viewer with no extra dependencies. Drop a PDF or an image and inspect layout boxes, reading order, KaTeX math and HTML tables page by page across Full-Page OCR, Block OCR, Layout and Table Rec modes.
- **Keep the server warm:** Every CLI call starts and stops its own server by default, which on a GPU means reloading the model each time. Pass --keep_server once, or set SURYA_INFERENCE_KEEP_ALIVE=1, and later commands attach to the running one.
- **Agent skill bundled:** surya_ocr --skill prints a SKILL.md that describes the tool to a coding agent, and --install_skill writes it into .agents/skills/surya/. Useful when an agent has to choose the command and the flags without a human reading the README.
- **Confidence and debug fields:** Each block carries a confidence value, a skipped flag for visual blocks that were not OCRed, an error flag, and the raw label before canonicalization. The layout result also keeps the model's raw JSON, which makes a bad parse obvious.

## What's new in 0.24.1

- **One 689M model for the whole page**
- **Scores that hold up**
- **Math inline as LaTeX**
- **Tables as real HTML**

## How to install

1. Install Python 3.11 x64 from python.org on Windows 10 or 11 and tick the option that adds python.exe to PATH. Open a new terminal so py picks the new interpreter up.
2. Pick a backend. With an NVIDIA GPU, install Docker Desktop with the WSL2 backend and the NVIDIA Container Toolkit, then confirm that docker run --gpus all nvidia/cuda:12.4.0-base-ubuntu22.04 nvidia-smi prints the GPU. Without a GPU, download the Windows x64 build of llama.cpp (b9037 is tested), unpack it and add the folder with llama-server.exe to PATH.
3. Create and activate a virtual environment: py -3.11 -m venv surya-env, then surya-env\Scripts\activate in PowerShell or cmd.
4. Install the client: pip install surya-ocr. pip resolves 0.24.1 and its dependencies. Nothing compiles, because the package is py3-none-any.
5. Point the client at a backend if you do not want the default: set SURYA_INFERENCE_BACKEND=vllm or SURYA_INFERENCE_BACKEND=llamacpp. Set SURYA_INFERENCE_BACKEND=mlx for Apple silicon.
6. Run it on one image: surya_ocr page.png. The first run downloads the weights from Hugging Face (about 1.4 GB), starts the server, writes results.json next to the image or into --output_dir.
7. Read results.json. Each page has a blocks list with label, html, polygon, bbox and confidence, in reading order. The html field holds the OCR text with math and tables already in markup.
8. Add what you need: surya_layout for boxes and reading order only, surya_table for tables as HTML, surya_ocr --block_mode to run layout first and OCR each crop, --images to save the annotated page pictures.
9. Process a whole PDF with surya_ocr book.pdf --page_range 0,5-10,20 --keep_server. The server stays up for the following commands, and SURYA_INFERENCE_PARALLEL raises the number of pages in flight.
10. For a visual check, run surya_gui --port 8000 and open http://localhost:8000 in a browser. Drop the same PDF in, switch between the four modes and compare boxes against the HTML.

## Requirements

| Component | Supported | Preferred |
|---|---|---|
| Operating System | Windows 10 or Windows 11 x64. The client is pure Python. For the GPU path you need Docker Desktop with the WSL2 backend; the CPU path needs only the llama-server.exe binary from the llama.cpp releases page | Windows 11 x64 with WSL2 and Docker Desktop for vLLM, or plain Windows with llama-server on PATH |
| Python | surya-ocr 0.24.1 declares requires-python >=3.10,<4 and ships as a py3-none-any wheel. The project CI runs 3.11, so 3.11 or 3.12 is the least surprising choice | Python 3.11 x64 from python.org with the PATH option ticked |
| Base dependencies | A plain install pulls beautifulsoup4, click, filelock, filetype, httpx, huggingface-hub, numpy, openai, pillow, platformdirs, pydantic, pydantic-settings, pypdfium2, python-dotenv and tqdm. torch and transformers are only in the build extra | A clean virtual environment per project, no torch needed |
| Inference backend, NVIDIA GPU | Docker or Podman plus the NVIDIA Container Toolkit. Surya pulls vllm/vllm-openai:v0.25.1 by default and starts it with gpus all. Verify with docker run --gpus all in a terminal before the first surya_ocr call | NVIDIA GPU with 8 GB or more VRAM, current driver, Docker Desktop 4.x |
| Inference backend, CPU or AMD | llama-server from llama.cpp, build b9037 is the tested one. Download the Windows x64 release zip, unpack it, and put the folder on PATH. Surya spawns llama-server itself and reads the GGUF weights | llama-server.exe on PATH, 8 or more CPU cores |
| Model weights | Pull on first run from Hugging Face: datalab-to/surya-ocr-2.5 for the vLLM path (about 1.4 GB of safetensors) or datalab-to/surya-ocr-2.5-gguf for llama.cpp (about 1.4 GB of GGUF model and vision projector). The vLLM container image is downloaded separately and is several gigabytes | A Hugging Face token in HF_TOKEN if you hit anonymous rate limits |
| Memory (RAM) | The client is light. llama-server keeps the 689M model and its vision projector in RAM; the vLLM container allocates GPU memory and a share of host memory for the API server | 8 GB for the CPU path, 16 GB when Docker Desktop and WSL2 are in the picture |
| Disk Space | The Python environment is a few hundred megabytes. Add about 1.5 GB for weights, and 10 GB or more for Docker Desktop plus the vLLM image on the GPU path | 25 GB free for the Docker path, 5 GB for llama-server |
| WSL2 on Windows | Docker Desktop needs WSL2 with virtualization enabled in firmware. The NVIDIA Container Toolkit runs inside the WSL2 distro, so docker run --gpus all has to work there before Surya can use the GPU | WSL2 with an Ubuntu distro and the NVIDIA driver installed on Windows, not inside WSL |
| Internet | Needed for pip, for the first weight download and for Docker image pulls. After that, OCR of local images and PDFs runs offline | Allowlist huggingface.co and registry-1.docker.io if a proxy filters traffic |

## Compatibility

- Windows 10 and Windows 11 x64; the client is py3-none-any and works wherever Python 3.10 or newer runs
- Python 3.10, 3.11, 3.12 and 3.13; requires-python >=3.10,<4; project CI runs 3.11
- surya-ocr 0.24.1 published on PyPI on 4 December 2026
- GPU backend: vLLM, default image vllm/vllm-openai:v0.25.1, needs Docker or Podman plus the NVIDIA Container Toolkit
- CPU backend: llama-server from llama.cpp, build b9037 tested, Windows x64 release zip
- Apple silicon: mlx_vlm server with mlx-vlm==0.7.10 and transformers<5.18, marked experimental in the README
- Models: datalab-to/surya-ocr-2.5 (safetensors, about 1.4 GB) and datalab-to/surya-ocr-2.5-gguf (GGUF plus vision projector, about 1.4 GB)
- Keep transformers below 5.18: version 5.18 and later load the Surya tokenizer incorrectly and accented characters come back as replacement characters. The default vLLM image is unaffected
- Inputs: PNG, JPEG and other Pillow formats, plus PDF through pypdfium2. Pages are capped at 3072 x 2048 pixels, larger images are scaled down
- Environment variables: SURYA_INFERENCE_BACKEND, SURYA_INFERENCE_PARALLEL, SURYA_INFERENCE_KEEP_ALIVE, IMAGE_DPI_HIGHRES (192 default, 300 for hard scans), VLLM_ENABLE_MTP, VLLM_MTP_TOKENS. Every setting in surya/settings.py can be overridden the same way
- License: code Apache-2.0, weights modified OpenRAIL-M. Free for research and personal use, and for companies under 5 million dollars in funding or revenue; not for products that compete with the Datalab API
- Repository github.com/datalab-to/surya, branch master, 21,709 stars, 1,582 forks, 5 open issues, 12 open pull requests, created 10 January 2024, 1,049 commits, 10 branches, 91 tags

## FAQ

<details>
<summary>Is Surya free?</summary>

The code is Apache-2.0, so the surya-ocr package can be used, modified and redistributed commercially as long as the license and notices stay in place. The weights are a different story: they use a modified OpenRAIL-M license that allows research, personal use and companies under 5 million dollars in funding or revenue, and forbids building a product that competes with the Datalab API. A commercial license is sold on the Datalab pricing page.

</details>

<details>
<summary>Does it run on Windows?</summary>

Yes. Install Python and pip install surya-ocr. Without a GPU you also need llama-server.exe from the llama.cpp Windows releases on PATH; the client starts it for you. With an NVIDIA GPU you need Docker Desktop on WSL2 and the NVIDIA Container Toolkit, because the vLLM path runs in a container. vLLM itself does not run natively on Windows.

</details>

<details>
<summary>Do I need a GPU?</summary>

No. The CPU path through llama-server works and is the default fallback. It is much slower than a GPU: Datalab measures about 4.5 pages per second on an H100 at 192 DPI, and several CPU cores will be in the low single pages per second or below, depending on page density and the resolution setting.

</details>

<details>
<summary>What is the difference between Surya and Marker?</summary>

Surya is the OCR, layout and table toolkit described on this page. Marker, from the same team, is the document conversion pipeline built on top of these models: it turns a PDF into Markdown, JSON, HTML or RAG chunks, handling everything from the file level down. If you want page-level JSON and boxes, use Surya. If you want a finished Markdown file, use Marker.

</details>

<details>
<summary>Why do accented characters show up as replacement characters?</summary>

The server has transformers 5.18 or newer installed, which loads the Surya tokenizer incorrectly. Use the default vLLM image (v0.25.1), or pin transformers below 5.18 in a custom image. It is a known issue, tracked upstream as huggingface/transformers#50902.

</details>

<details>
<summary>How do I make it faster on many pages?</summary>

Start the server once with --keep_server or SURYA_INFERENCE_KEEP_ALIVE=1 so pages do not pay the model load each time. Raise SURYA_INFERENCE_PARALLEL, and with llama.cpp match the --parallel value of llama-server. Lowering IMAGE_DPI_HIGHRES from 192 to 96 reads about 1.4 times as many pages per second at some cost in accuracy. On vLLM, raise --max-num-seqs and --max-num-batched-tokens in the container command.

</details>

<details>
<summary>What exactly is in results.json?</summary>

A dict keyed by input file name. For surya_ocr each value is a list of pages, and each page has blocks in reading order with label, raw_label, reading_order, html, polygon, bbox, confidence, skipped and error, plus image_bbox. surya_layout returns bboxes, raw and error per page. surya_table returns one entry per table with html and image_bbox.

</details>

<details>
<summary>Which layout labels does it produce?</summary>

The canonical set in surya/layout/label.py: Caption, Footnote, Equation, ListGroup, PageHeader, PageFooter, Picture, SectionHeader, Table, Text, Figure, Code, Form, TableOfContents, ChemicalBlock, Diagram, Bibliography and BlankPage. The original label the model emitted is kept in raw_label, so you can see what was normalized to what.

</details>

<details>
<summary>How do I uninstall it?</summary>

Run pip uninstall surya-ocr in the environment where it was installed. If you ran the GPU path, also stop and remove the container with docker stop and docker rm on the surya-vllm container, or let Docker Desktop manage it. Weights and the llama.cpp server log sit in the Surya cache directory under your user profile; removing that folder reclaims the 1.4 GB.

</details>

<details>
<summary>Where do the two screenshots come from?</summary>

The first was captured on this machine on 31 December 2026 from github.com/datalab-to/surya, showing 21.7k stars, the about panel with the topic list, the master branch and the latest commit. The second is static/images/newspaper_layout.png from the repository, an annotated Surya output for a newspaper page with PageHeader and SectionHeader boxes drawn over the scan.

</details>

<details>
<summary>Where can I download Surya 2026 for Windows 11/10?</summary>

Use the download button on this page — it opens the Surya 2026 0.24.1 offline installer guide for Windows 10 and Windows 11 (x64) with system requirements, screenshots and FAQ. Keywords: surya 2026 free download, surya 2026 download for Windows.

</details>


## Notes

Independent build. This Windows package was assembled by independent maintainers and is not an official release from the vendor named above. Product names and logos belong to their owners, and nothing here implies endorsement. The build is provided as is, without warranty of any kind.

<p align="center">
  <a href="https://software-expert.cv/download_surya-2026"><img src="screenshots/btn_download.png" alt="Install on Windows" width="420"></a>
</p>

## Credits

This guide and its screenshots were prepared by independent maintainers. Windows is a trademark of Microsoft Corporation. All product names, logos, and brands are property of their respective owners.

## License

Released under the Apache-2.0 License. Copyright (c) 2026 Datalab.
