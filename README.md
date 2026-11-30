# CDS Pricer

[![CI](https://github.com/mdantschenko/CDS_Pricer/actions/workflows/ci.yml/badge.svg)](https://github.com/mdantschenko/CDS_Pricer/actions/workflows/ci.yml)

A credit default swap pricer in C++20 built on [QuantLib](https://www.quantlib.org/), with a web frontend for
exploring how CDS pricing works. Changing an OIS rate, a CDS spread or a contract term immediately updates the
discount factors, default probabilities, CDS values and expected cash flows.

There is no market data feed: all rates and spreads are sample values entered in the frontend.

![CDS Pricer](docs/screenshot.png)

## Features

- **OIS discount curve** with a tenor picker for the curve pillars
- **CDS hazard rate curve** with survival and default probabilities per quarter
- **CDS valuation**: market value, premium leg, protection leg, fair spread and fair upfront per contract
- **Sensitivities**: bucketed CS01 and IR01 per contract, i.e. the change in market value when a single CDS spread
  or OIS rate pillar rises by 1 bp, with the total over all pillars
- **Expected cash flows**: probability-weighted, discounted premium and protection payments per quarter and the
  cumulative value over the life of the contract
- **Live recalculation** on every input change, with an error message for invalid input

## How it works

**1. OIS curve: discount factors.** A payment in the future is worth less today. An OIS rate is the fixed rate
at which the fixed and the floating leg of an overnight index swap have the same value today. Bootstrapping
derives the discount factors implied by the OIS rates: for every date `t`, `DF(t)` is the value today of 1 EUR
paid at `t`.

**2. CDS curve: survival and default probabilities.** A quoted CDS spread is a fair spread: at inception, the
premiums the buyer pays and the protection the buyer receives have the same value. Bootstrapping derives the
default probabilities implied by the CDS spreads, tenor by tenor. These are risk-neutral probabilities, so they
include the premium investors demand for bearing credit risk. The result is, for every date, the survival
probability `S(t)`, the default probability `1 - S(t)` up to that date and the default probability within each
quarter.

**3. Valuation: premium leg against protection leg.** A CDS has two sides:

- the **premium leg**, paid by the protection buyer as long as the reference entity survives:<br>
  `notional × contract spread × accrual fraction × S(t) × DF(t)`, summed over all coupon periods, plus the
  premium accrued up to a default
- the **protection leg**, paid by the protection seller if the reference entity defaults:<br>
  `notional × (1 - recovery rate) × default probability in the period × DF(t)`, summed over all periods

The market value for the buyer is the protection leg minus the premium leg. The **fair spread** is the contract
spread at which both legs are equal, the **fair upfront** is the one-off payment that makes the contract worth
zero at its agreed spread. The **expected cash flows** chart shows both legs quarter by quarter.

**Standard contract dates.** Contracts follow the ISDA standard conventions. Coupons are paid quarterly on the 20th
of March, June, September and December. Maturities roll only twice a year, on 20 March and 20 September: a 5Y
contract traded on 2 March 2026 matures on 20 December 2030, one traded on 20 March 2026 on 20 June 2031. The first
coupon accrues from the last coupon date before the trade, and the buyer gets the premium accrued before the trade
back at settlement. Both the calibration and the valuation use QuantLib's ISDA standard model (`IsdaCdsEngine`).

## Project structure

```
core/       pricing logic (curves, valuation, conventions, data)
server/     HTTP server (cpp-httplib), JSON mapping, main.cpp
tests/      tests of the pricer's logic
frontend/   HTML, CSS and JavaScript; Chart.js in vendor/
```

`server/main.cpp` runs the pricing steps in this order:

| Step | File | Built with |
|---|---|---|
| Discount curve | `core/OisCurve.hpp` | `OvernightIndex`, `OISRateHelper`, `PiecewiseYieldCurve<Discount, LogLinear>` |
| Contract dates | `core/CdsDates.hpp` | `cdsMaturity`, `MakeSchedule` with `DateGeneration::CDS2015` |
| Hazard rate curve | `core/CdsCurve.hpp` | `SpreadCdsHelper` (ISDA model), `PiecewiseDefaultCurve<HazardRate, BackwardFlat>` |
| Valuation | `core/CdsValuation.hpp` | `CreditDefaultSwap`, `IsdaCdsEngine` |
| Expected cash flows | `core/ExpectedCashFlows.hpp` | the `IsdaCdsEngine` formulas, split into coupon periods |
| Sensitivities | `core/Sensitivities.hpp` | bump one pillar by 1 bp, bootstrap both curves again, revalue all contracts |

## Build and run

Requirements: a C++20 compiler, CMake, QuantLib, Boost, cpp-httplib and nlohmann/json.
On macOS with Homebrew:

```sh
brew install cmake quantlib cpp-httplib nlohmann-json
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/cds_pricer
```

On Windows with [vcpkg](https://vcpkg.io/) and MinGW-w64 GCC (which includes Ninja), in PowerShell:

```powershell
C:\vcpkg\vcpkg.exe install quantlib cpp-httplib nlohmann-json --triplet x64-mingw-static --host-triplet x64-mingw-static
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=g++ `
  -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake `
  -DVCPKG_TARGET_TRIPLET=x64-mingw-static
cmake --build build
.\build\cds_pricer.exe
```

Update vcpkg first with `git -C C:\vcpkg pull`: with QuantLib 1.40, a CDS at the market spread is off by one day of
premium, while 1.44 prices it at zero.

Then open http://localhost:8080.

Run the tests with:

```sh
ctest --test-dir build --output-on-failure
```

## License

MIT, see [LICENSE](LICENSE). Chart.js is included under its MIT license, see
[frontend/vendor/LICENSE-chartjs.md](frontend/vendor/LICENSE-chartjs.md).
