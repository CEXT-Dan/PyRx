---
module: PyDb
class: RadialDimensionLarge
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:24951
binding: PyRxCore/PyDbDimension.cpp:2297
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbDimension.cpp:2482 (binding side) vs M:\Dev\ArxSdk\ARX2028\inc\dbdim.h:842 (C++/SDK side)
  Evidence: `PyDbRadialDimensionLarge::className()` at PyRxCore/PyDbDimension.cpp:2482-2485 returns `"AcDbRadialDimension"`, omitting `Large`; the SDK class is `AcDbRadialDimensionLarge` at M:\Dev\ArxSdk\ARX2028\inc\dbdim.h:842 (also M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcDb\AcDbRadialDimensionLarge.h:10). The identical return string at PyRxCore/PyDbDimension.cpp:2255-2258 is the sibling `PyDbRadialDimension::className()`, confirming a copy-paste error; `desc()` at PyRxCore/PyDbDimension.cpp:2487-2490 correctly uses `AcDbRadialDimensionLarge::desc()`. The `.def("className", ...)` at PyRxCore/PyDbDimension.cpp:2322 exposes this wrong value via `pyrx/PyDb.pyi:25031`.
  Proposed fix: Change the return in `PyDbRadialDimensionLarge::className()` to `"AcDbRadialDimensionLarge"`.
- [INFO] TEST_GAP — PyRxCore/PyDbDimension.cpp:2297 (binding side) vs AI/Data/classes_without_tests.json:1610-1613 (C++/SDK side)
  Evidence: `RadialDimensionLarge` is listed in `AI/Data/classes_without_tests.json:1610-1613` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from the `className()` finding above, the reviewed layers agree: the `class_<...>` chain at PyRxCore/PyDbDimension.cpp:2297-2326 matches the `.pyi` slice at pyrx/PyDb.pyi:24951-25105 as a set (7 `init` overloads plus `*args`/`__reduce__` generated stubs at pyrx/PyDb.pyi:25015-25019), the declarations at PyRxCore/PyDbDimension.h:478-528, and the SDK `AcDbRadialDimensionLarge` at M:\Dev\ArxSdk\ARX2028\inc\dbdim.h:842-901; wrapper bodies at PyRxCore/PyDbDimension.cpp:2329-2508 forward each getter/setter to the same-named `impObj()` member with `PyThrowBadEs` for `Acad::ErrorStatus` setters, constructors at PyRxCore/PyDbDimension.cpp:2354-2367 map `dimText`/`styleId` in SDK order, and every `DS.ARGS` id 7899-7915 matches its `acdbradialdimensionlarge__*` entry in pyrx/doc_utils/resources/docstrings.json:39519-39603.
  Proposed fix: Add a CAD test exercising construction, the getters/setters, and `className()`/`desc()` on a `RadialDimensionLarge`.
