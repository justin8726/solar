# Texas Instruments TIDA-010938 converter firmware

The matching controller target is TI's TMS320F280039C. TI provides the firmware source under its commercial SDK terms. This folder contains a retrieval helper. The ZIP does not redistribute TI's source.

## Read the source

From this folder, run with Python 3 and curl installed:

```sh
python get_ti_source.py ti-source
```

That fetches the F280039C CCS project specification, SysConfig configuration, MCU entry point, settings, inverter and converter control source, MPPT header, and debugger/lab files from TI's DigitalPower SDK 5.06.00.00. For the license and full release, see [TI's SDK page](https://www.ti.com/tool/C2000WARE-DIGITALPOWER-SDK) and [SDK manifest](https://dev.ti.com/tirex/explore/content/C2000Ware_DigitalPower_SDK_5_06_00_00/docs/manifest.html).

## Build the reference project

Install TI Code Composer Studio and C2000Ware DigitalPower SDK. Use CCS Resource Explorer to import TIDA-010938 targeting F280039C, or import the project specification in the installed SDK at:

```text
solutions/tida_010938/f28003x/ccs/sinv_f280039c_nonpowerSUITE.projectspec
```

Use the installed SDK copy for building, because the project references SDK-level DriverLib, libraries and device support. The downloaded source subset is for review. See the [TI project page and software guide](https://dev.ti.com/tirex/explore/content/C2000Ware_DigitalPower_SDK_5_06_00_00/docs/html_guide/TIDA-010938.html).

The firmware targets the included TI reference design. The earlier 5 kW, 24–300 V converter concept requires its own electrical adaptation and firmware validation. No CCS build, flashing, or power-stage testing was performed for this package.
