# CDS Pricer

CDS pricer in C++ with QuantLib, built like the Excel model `QuantLib-Test-CDS.xlsx`:

| Excel sheet   | C++ class      |
|---------------|----------------|
| OIS_Kurve     | `OisCurve`     |
| CDS_Kurve     | `CdsCurve`     |
| CDS_Bewertung | `CdsValuation` |

## Setup

```sh
brew install cmake quantlib cpp-httplib nlohmann-json
```

## Run

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/cds_pricer
```

Open http://localhost:8080, adjust the inputs and press **Calculate**.
