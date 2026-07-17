FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    git \
    vulkan-tools \
    libvulkan-dev \
    mesa-vulkan-drivers \
    glslc \
    libxxf86vm-dev \
    libxi-dev \
    libxrandr-dev \
    libxinerama-dev \
    libxcursor-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY . .

#RUN mkdir -p /usr/share/glvnd/egl_vendor.d/ && \
#    echo '{"file_format_version":"1.0.0","ICD":{"library_path":"libEGL_nvidia.so.0"}}' > /usr/share/glvnd/egl_vendor.d/10_nvidia.json

#RUN mkdir -p /usr/share/vulkan/icd.d/ && \
#   echo '{"file_format_version" : "1.0.0", "ICD" : {"library_path" : "libGLX_nvidia.so.0", "api_version" : "1.3.277"}}' > /usr/share/vulkan/icd.d/nvidia_icd.json

RUN cmake -B build -S project -DCMAKE-BUILD_TYPE=Release -DSDL_X11_XSCRNSAVER=OFF -DSDL_X11_XTEST=OFF && \
    cmake --build build --config Release --parallel 8 && \
    ln -s /app/build/shaders /app/shaders

WORKDIR /app/build

CMD [ "./build/GameTheLife" ]