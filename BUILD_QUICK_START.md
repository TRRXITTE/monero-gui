# TRAAITT GUI - Quick Start Guide

**Last Updated:** December 27, 2025

---

## 🚀 Quick Build

### One-Command Build

```bash
cd /Users/traaitt/Documents/GitHub/monero-gui

# Build everything (GUI + CLI tools)
make -j8
```

### GUI Only

```bash
make traaittwallet++ -j8
```

---

## ▶️ Running the Application

### GUI Application

```bash
# Method 1: Direct execution (recommended)
./bin/traaittwallet++.app/Contents/MacOS/traaittwallet++

# Method 2: With Cocoa platform
QT_QPA_PLATFORM=cocoa ./bin/traaittwallet++.app/Contents/MacOS/traaittwallet++

# Method 3: With debugging
QT_DEBUG_PLUGINS=1 ./bin/traaittwallet++.app/Contents/MacOS/traaittwallet++
```

### CLI Tools

```bash
cd dist/

# Network daemon
./XTEnetwork

# Modern CLI wallet
./cmdwalletbeta

# Original CLI wallet
./traaittwallet++

# RPC service
./XTEservice

# Wallet API
./XTEwalletapi
```

---

## 🔧 Clean Build

If you need to rebuild from scratch:

```bash
# Clean everything
rm -rf CMakeCache.txt CMakeFiles/ bin/ src/CMakeFiles/
rm -f src/qrc_qml.cpp src/traaittwallet++_autogen/

# Reconfigure
cmake -DCMAKE_OSX_ARCHITECTURES=x86_64 \
      -DOPENSSL_ROOT_DIR=/Users/traaitt/x86 \
      -DOPENSSL_INCLUDE_DIR=/Users/traaitt/x86/include \
      -DOPENSSL_SSL_LIBRARY=/Users/traaitt/x86/lib/libssl.a \
      -DOPENSSL_CRYPTO_LIBRARY=/Users/traaitt/x86/lib/libcrypto.a \
      -DCMAKE_PREFIX_PATH=/usr/local/opt/qt@5 .

# Build
make traaittwallet++ -j8
```

---

## 🧪 Testing

### Test QML Loading

```bash
# This will load QML and exit with code 0 if successful
./bin/traaittwallet++.app/Contents/MacOS/traaittwallet++ --test-qml
echo "Exit code: $?"
```

### Check Executable

```bash
# Verify architecture
file bin/traaittwallet++.app/Contents/MacOS/traaittwallet++
# Should show: Mach-O 64-bit executable x86_64

# Check size
ls -lh bin/traaittwallet++.app/Contents/MacOS/traaittwallet++
# Should be ~11-12 MB

# Verify Qt linking
otool -L bin/traaittwallet++.app/Contents/MacOS/traaittwallet++ | grep Qt
# Should show Qt 5.15.18 frameworks
```

---

## ⚠️ Troubleshooting

### Build Fails

**Qt not found:**
```bash
export CMAKE_PREFIX_PATH=/usr/local/opt/qt@5
cmake .
```

**QRC needs rebuild:**
```bash
rm src/qrc_qml.cpp
make traaittwallet++
```

**Dependency issues:**
```bash
# Update submodules
git submodule update --init --recursive
```

### Runtime Issues

**No output when running:**
```bash
# The custom message handler swallows debug output
# Check if process is running:
ps aux | grep traaittwallet
```

**Window doesn't appear:**
```bash
# This is a known issue - see FINAL_BUILD_REPORT.md
# Process runs successfully but window not visible
# Workaround: WalletBackend integration needed
```

---

## 📁 Important Locations

```
monero-gui/
├── bin/traaittwallet++.app/          # Built GUI application
│   └── Contents/MacOS/traaittwallet++ # Executable
├── dist/                              # CLI tools
│   ├── XTEnetwork
│   ├── cmdwalletbeta
│   ├── traaittwallet++
│   ├── XTEservice
│   └── XTEwalletapi
├── wallet/api/wallet2_api.h           # Monero API stubs
├── src/main/main.cpp                  # Application entry
├── main.qml                           # Main UI
└── FINAL_BUILD_REPORT.md              # Complete documentation
```

---

## 📊 Build Status Check

```bash
# Verify everything built successfully
ls -lh bin/traaittwallet++.app/Contents/MacOS/traaittwallet++
ls -lh dist/

# Check process can start
timeout 5 ./bin/traaittwallet++.app/Contents/MacOS/traaittwallet++ &
sleep 2
ps aux | grep traaittwallet
pkill traaittwallet
```

Expected output:
```
-rwxr-xr-x  11.8M  traaittwallet++  # GUI (x86_64)
-rwxr-xr-x   7.1M  XTEnetwork       # Daemon
-rwxr-xr-x   9.1M  cmdwalletbeta    # CLI wallet
...
Process running successfully
```

---

## 🎯 Quick Commands Reference

```bash
# Full rebuild
make clean && make -j8

# GUI only rebuild
make traaittwallet++ -j8

# Run GUI
./bin/traaittwallet++.app/Contents/MacOS/traaittwallet++

# Run CLI wallet
./dist/cmdwalletbeta

# Test QML
./bin/traaittwallet++.app/Contents/MacOS/traaittwallet++ --test-qml

# Check help
./bin/traaittwallet++.app/Contents/MacOS/traaittwallet++ --help
```

---

## 📖 Further Reading

- **Complete Documentation:** [FINAL_BUILD_REPORT.md](FINAL_BUILD_REPORT.md)
- **Conversion Details:** [TRAAITT_CONVERSION_NOTES.md](TRAAITT_CONVERSION_NOTES.md)
- **Build Status:** [BUILD_STATUS.md](BUILD_STATUS.md)

---

**Questions?** Check FINAL_BUILD_REPORT.md for comprehensive information.
