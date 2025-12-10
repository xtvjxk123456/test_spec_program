#!/bin/bash
# Setup script for Pixie Renderer 2.2.6

set -e

PIXIE_VERSION="2.2.6"
PIXIE_SOURCE_URL="https://sourceforge.net/projects/pixie/files/Pixie/${PIXIE_VERSION}/pixie-${PIXIE_VERSION}.tar.gz"
PIXIE_DIR="third_party/pixie"

echo "Setting up Pixie Renderer ${PIXIE_VERSION}..."

# Create directories
mkdir -p ${PIXIE_DIR}
mkdir -p ${PIXIE_DIR}/include
mkdir -p ${PIXIE_DIR}/lib
mkdir -p ${PIXIE_DIR}/bin
mkdir -p ${PIXIE_DIR}/shaders

# Download Pixie source
if [ ! -f "pixie-${PIXIE_VERSION}.tar.gz" ]; then
    echo "Downloading Pixie source..."
    wget ${PIXIE_SOURCE_URL} -O pixie-${PIXIE_VERSION}.tar.gz
fi

# Extract
if [ ! -d "pixie-${PIXIE_VERSION}" ]; then
    echo "Extracting..."
    tar -xzf pixie-${PIXIE_VERSION}.tar.gz
fi

# Copy headers
echo "Setting up headers..."
cp -r pixie-${PIXIE_VERSION}/src/* ${PIXIE_DIR}/include/

# Build Pixie if not already built
if [ ! -f "${PIXIE_DIR}/bin/render" ]; then
    echo "Building Pixie..."
    cd pixie-${PIXIE_VERSION}

    # Create build directory
    mkdir -p build
    cd build

    # Configure
    cmake .. \
        -DCMAKE_INSTALL_PREFIX=${PWD}/../../${PIXIE_DIR} \
        -DBUILD_SHARED_LIBS=ON \
        -DENABLE_STATIC=OFF

    # Build
    make -j$(nproc)

    # Install
    make install

    cd ../..
fi

# Create example shaders
echo "Setting up shaders..."
cat > ${PIXIE_DIR}/shaders/liquidMaterial.sl << 'EOF'
surface liquidMaterial(
    color color = color(0.2, 0.4, 0.8);
    float transparency = 0.85;
    float refractiveIndex = 1.33;
    float reflectivity = 0.2;
    float surfaceTension = 0.0728;
    float viscosity = 0.001;
    color absorption = color(0.1, 0.3, 0.5);
    color scattering = color(0.2, 0.2, 0.2);
)
{
    // Calculate surface normal
    normal Nf = faceforward(normalize(N), I);

    // Calculate reflection vector
    vector R = reflect(I, Nf);

    // Calculate refraction using Snell's law
    vector T;
    float kr, kt;
    fresnel(I, Nf, refractiveIndex, kr, kt, R, T);

    // Base color
    Ci = color * (1 - transparency);

    // Add reflection
    Ci += reflectivity * kr * trace(R, "bias", 0.001);

    // Add refraction
    if (kt > 0) {
        Ci += transparency * kt * trace(T, "bias", 0.001) * exp(-absorption * length(T));
    }

    // Transparency
    Oi = color(transparency);

    // Premultiply
    Ci *= Oi;
}
EOF

# Compile shader
if command -v shaderdl >/dev/null 2>&1; then
    echo "Compiling liquid shader..."
    shaderdl ${PIXIE_DIR}/shaders/liquidMaterial.sl -o ${PIXIE_DIR}/shaders/liquidMaterial.slo
fi

echo "Pixie Renderer setup complete!"
echo "Location: ${PIXIE_DIR}"
echo ""
echo "Note: You may need to add ${PIXIE_DIR}/bin to your PATH"
echo "and ${PIXIE_DIR}/lib to your LD_LIBRARY_PATH"