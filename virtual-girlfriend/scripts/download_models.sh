#!/bin/bash

# Model Download Guide for Virtual Girlfriend Project

echo "========================================="
echo "Virtual Girlfriend - Model Download Guide"
echo "========================================="
echo ""
echo "This script provides download links and instructions for all required models."
echo ""

# Create models directory
mkdir -p ../resources/models

echo "1. LLM Model (DeepSeek-R1-Distill-Qwen-7B GGUF)"
echo "   URL: https://huggingface.co/mradermacher/DeepSeek-R1-Distill-Qwen-7B-GGUF/resolve/main/DeepSeek-R1-Distill-Qwen-7B.Q4_K_M.gguf"
echo "   Save to: resources/models/deepseek-r1-distill-qwen-7b.Q4_K_M.gguf"
echo "   Size: ~4.5 GB"
echo ""
echo "   Download command:"
echo "   wget -P ../resources/models/ https://huggingface.co/mradermacher/DeepSeek-R1-Distill-Qwen-7B-GGUF/resolve/main/DeepSeek-R1-Distill-Qwen-7B.Q4_K_M.gguf"
echo ""

echo "2. Whisper ASR Model"
echo "   URL: https://huggingface.co/ggerganov/whisper.cpp/resolve/main/ggml-base.bin"
echo "   Save to: resources/models/whisper-base.bin"
echo "   Size: ~150 MB"
echo ""
echo "   Download command:"
echo "   wget -P ../resources/models/ https://huggingface.co/ggerganov/whisper.cpp/resolve/main/ggml-base.bin"
echo ""

echo "3. VITS TTS Model"
echo "   URL: https://huggingface.co/ESRESEARCH/vits-japanese-model/resolve/main/japanese.pth"
echo "   Save to: resources/models/vits_model.pth"
echo "   Size: ~200 MB"
echo ""
echo "   Download command:"
echo "   wget -P ../resources/models/ https://huggingface.co/ESRESEARCH/vits-japanese-model/resolve/main/japanese.pth"
echo ""

echo "4. Live2D Haru Model"
echo "   URL: https://www.live2d.com/download/cubism-sdk/sample-1/haru/"
echo "   Extract to: resources/live2d/Haru/"
echo "   Size: ~100 MB"
echo ""
echo "   Manual download required from Live2D website"
echo ""

echo "========================================="
echo "Total download size: ~5 GB"
echo "========================================="
echo ""
echo "After downloading all models, run: ./build_linux.sh"
echo ""
