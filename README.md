# JSON Serializer for w-M-Bus Meter Data

An embedded-friendly C library for serializing water/utility meter reading data into a predefined JSON format, suitable for gateway and backend integration in smart-meter systems.

## Project Overview

This library provides a lightweight, buffer-safe implementation for converting internal meter data structures into JSON format. It is designed specifically for embedded systems with constrained resources, targeting platforms like STM32, ESP32, and similar IoT devices.

**Note:** w-M-Bus radio communication, OMS protocols, encryption, and real meter interaction are out of scope. This library focuses purely on data serialization.

## Platform & Implementation

- **Language:** C
- **Target Platforms:** Embedded systems (STM32, ESP32, Arduino, etc.)
- **No external dependencies:** All JSON generation is implemented from scratch
- **Memory-efficient:** Uses stack-based buffer management with overflow protection

### Justification
C was chosen because:
- Maximum compatibility with embedded environments
- Minimal memory footprint
- Direct control over buffer management
- Industry standard for firmware development
- No runtime overhead from higher-level abstractions

## Data Model

### Internal Data Structures

```c
typedef struct {
    char timestamp[20];           // Format: "YYYY-MM-DD HH:MM"
    char meter_datetime[20];      // Format: "YYYY-MM-DD HH:MM"
    float total_m3;               // Meter reading value
    char status[10];              // Status string (e.g., "OK", "ERROR")
} DataPoint;

typedef struct {
    char media[10];               // Media type (e.g., "water", "gas")
    char meter[20];               // Meter type identifier
    char deviceId[30];            // Device identifier
    char unit[5];                 // Unit of measurement (e.g., "m3")
    DataPoint data;               // Single data point (extensible for multiple)
} Device;

typedef struct {
    char gatewayId[20];           // Gateway identifier
    char date[11];                // Date format: "YYYY-MM-DD"
    char deviceType[15];          // Device type (e.g., "stromleser", "wasserzähler")
    int interval_minutes;         // Reading interval in minutes
    int total_readings;           // Total number of readings
    Device device;                // Device data (single device in current version)
} Gateway;
```

**Assumptions:**
- Single device per gateway (extensible to multiple devices)
- Single data point per device (extensible to multiple readings)
- Fixed-size string buffers (suitable for embedded systems)
- Maximum JSON output: ~1024 bytes for typical data

## API Reference

### `serialize_to_json()`

```c
int serialize_to_json(const Gateway *gw, char *out, size_t out_size);
```

**Parameters:**
- `gw` - Pointer to initialized Gateway structure
- `out` - Output buffer for JSON string
- `out_size` - Size of output buffer in bytes

**Return values:**
- `0` - Success
- `-1` - Error (typically buffer too small)

**Error Handling:**
- Validates buffer bounds before writing
- Returns error code if output would exceed buffer size
- No partial output on failure

**Buffer Size Recommendation:**
- Minimum: 512 bytes
- Recommended: 1024 bytes
- Maximum typical JSON size: ~850 bytes

**Example Usage:**
```c
Gateway gw = {
    .gatewayId = "gateway_1234",
    .date = "1970-01-01",
    .deviceType = "stromleser",
    .interval_minutes = 15,
    .total_readings = 1,
    .device = {
        .media = "water",
        .meter = "waterstarm",
        .deviceId = "stromleser_50898527",
        .unit = "m3",
        .data = {
            .timestamp = "1970-01-01 00:00",
            .meter_datetime = "1970-01-01 00:00",
            .total_m3 = 107.752,
            .status = "OK"
        }
    }
};

char json[1024];
if (serialize_to_json(&gw, json, sizeof(json)) == 0) {
    printf("%s\n", json);
} else {
    printf("Error: JSON buffer too small\n");
}
```

## JSON Output Format

The library generates exactly the following JSON structure:

```json
[
  {
    "gatewayId": "gateway_1234",
    "date": "1970-01-01",
    "deviceType": "stromleser",
    "interval_minutes": 15,
    "total_readings": 1,
    "values": {
      "device_count": 1,
      "readings": [
        {
          "media": "water",
          "meter": "waterstarm",
          "deviceId": "stromleser_50898527",
          "unit": "m3",
          "data": [
            {
              "timestamp": "1970-01-01 00:00",
              "meter_datetime": "1970-01-01 00:00",
              "total_m3": 107.752,
              "status": "OK"
            }
          ]
        }
      ]
    }
  }
]
```

**Key Properties:**
- Outer element is always a JSON array (future: multiple gateways)
- Field names are fixed and must not be modified
- Numeric values (interval_minutes, total_readings, total_m3) are NOT strings
- No additional fields beyond those specified
- Floating-point values (total_m3) use 3 decimal places

## Build & Run Instructions

### Prerequisites
- GCC or compatible C compiler (e.g., arm-gcc, clang)
- Standard C library (libc)

### Building on Windows with LLVM-MinGW

```powershell
cd c:\Users\haran\json_meter_serializer
& "C:\Users\haran\AppData\Local\Microsoft\WinGet\Packages\MartinStorsjo.LLVM-MinGW.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\llvm-mingw-20251216-ucrt-x86_64\bin\gcc.exe" -I include src/serializer.c examples/main.c -o example.exe
.\example.exe
```

### Building on Linux/macOS

```bash
cd json_meter_serializer
gcc -I include src/serializer.c examples/main.c -o example
./example
```

### Building with ARM Cross-Compiler (STM32)

```bash
arm-none-eabi-gcc -I include src/serializer.c -c -o serializer.o
```

### Expected Output

```
[
  {
    "gatewayId": "gateway_1234",
    "date": "1970-01-01",
    "deviceType": "stromleser",
    "interval_minutes": 15,
    "total_readings": 1,
    "values": {
      "device_count": 1,
      "readings": [
        {
          "media": "water",
          "meter": "waterstarm",
          "deviceId": "stromleser_50898527",
          "unit": "m3",
          "data": [
            {
              "timestamp": "1970-01-01 00:00",
              "meter_datetime": "1970-01-01 00:00",
              "total_m3": 107.752,
              "status": "OK"
            }
          ]
        }
      ]
    }
  }
]
```

## Project Structure

```
json_meter_serializer/
├── include/
│   └── serializer.h          # Public API header
├── src/
│   └── serializer.c          # Core implementation
├── examples/
│   └── main.c                # Example application
├── README.md                 # This file
└── LICENSE                   # MIT License (optional)
```

## Design Decisions

### 1. **Fixed-Size Buffers**
- Uses fixed-size character arrays instead of dynamic allocation
- Rationale: Deterministic memory usage on embedded systems, no malloc/free overhead

### 2. **Single Device per Gateway**
- Current implementation supports one device per gateway
- Rationale: Simplicity and lower memory footprint; easily extensible to arrays
- Future extension: Array of Device structures with dynamic iteration

### 3. **Single Data Point per Device**
- Each device contains a single DataPoint
- Rationale: Common for instantaneous meter readings; can be extended to store multiple readings

### 4. **snprintf for Safety**
- Uses snprintf() with explicit buffer bounds checking
- Rationale: Prevents buffer overflow attacks; robust error handling

### 5. **No External JSON Libraries**
- Entire JSON generation implemented manually with string formatting
- Rationale: Minimal dependencies; full control over output format; suitable for embedded environments

### 6. **Transport Agnostic**
- Core library has no UART, MQTT, or network code
- Rationale: Decouples serialization from communication; easier to integrate into different systems

## Possible Extensions

### 1. **Support for Multiple Devices**
```c
typedef struct {
    Device devices[MAX_DEVICES];
    int device_count;
} Gateway;
```

### 2. **Support for Multiple Data Points per Device**
```c
typedef struct {
    Device device;
    DataPoint readings[MAX_READINGS];
    int reading_count;
} Gateway;
```

### 3. **Support for Multiple Gateways in Single Serialization**
```c
int serialize_multiple_gateways(const Gateway *gateways, int count, char *out, size_t out_size);
```

### 4. **Deserialization (JSON to struct)**
Implement a reverse function to parse JSON back into Gateway structures.

### 5. **Configurable Float Precision**
Allow callers to specify decimal places for floating-point values.

### 6. **Streaming Serialization**
Support serialization to a callback function for devices with limited RAM.

## Testing Recommendations

### 1. **Buffer Overflow Test**
- Provide small buffer (e.g., 10 bytes) and verify error handling

### 2. **Boundary Conditions**
- Test with maximum string lengths
- Test with edge case float values

### 3. **Format Validation**
- Parse generated JSON with a JSON validator
- Verify field names and structure match specification exactly

### 4. **Memory Test**
- Profile memory usage on target platform
- Verify no stack overflow with recursive calls

## GitHub Repository

This project is hosted on GitHub at: [Your GitHub URL]

**Repository Quality:**
- Clear commit history
- Organized folder structure
- Complete documentation
- Example code that builds and runs successfully

## License

MIT License (optional)

## Author Notes

This implementation prioritizes:
- **Simplicity:** Easy to understand and modify
- **Robustness:** Safe buffer handling and error checking
- **Embeddedness:** No unnecessary dependencies, minimal overhead
- **Maintainability:** Clear code with comments, extensible design

The library is production-ready for embedded w-M-Bus gateway applications and can be integrated into real firmware projects with minimal adaptation.
