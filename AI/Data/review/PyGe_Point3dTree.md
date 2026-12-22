---
module: PyGe
class: Point3dTree
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:3781
binding: PyRxCore/PyGePoint3dTree.cpp:230
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGePoint3dTree.cpp:261-274 vs PyRxCore/nanoflann.hpp:3180-3181
  Evidence: `radiusSearch` passes the caller's `radius` unchanged to `pTree->radiusSearch` (PyRxCore/PyGePoint3dTree.cpp:266) and appends `ret_matches.at(idx).second` unchanged as a distance (PyRxCore/PyGePoint3dTree.cpp:270-271). The tree uses `nanoflann::L2_Simple_Adaptor` (PyRxCore/PyGePoint3dTree.cpp:178-179), for which nanoflann states: "If L2 norms are used, search radius and all returned distances are actually squared distances" (PyRxCore/nanoflann.hpp:3180-3181; metric sums `diff * diff`, PyRxCore/nanoflann.hpp:873-883). A caller passing Euclidean `radius=2` (pyrx/PyGe.pyi:3790-3792, DS.ARGS at PyRxCore/PyGePoint3dTree.cpp:233) therefore gets only points within sqrt(2), and every returned "distance" is squared. The existing test (tests/test_core/test_PyGe/test_Point3dTree.py:50-61) uses a distance of 1, where squared == plain, so it masks the defect.
  Proposed fix: Pass `radius * radius` to nanoflann and append `std::sqrt(ret_matches.at(idx).second)` for the returned distances.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGePoint3dTree.cpp:276-289 vs PyRxCore/nanoflann.hpp:3147-3148
  Evidence: `knnSearch` appends `out_dist_sqr.at(idx)` unchanged as a distance (PyRxCore/PyGePoint3dTree.cpp:286; the local is even named `out_dist_sqr`, PyRxCore/PyGePoint3dTree.cpp:280). The tree uses `nanoflann::L2_Simple_Adaptor` (PyRxCore/PyGePoint3dTree.cpp:178-179), and nanoflann states for `knnSearch`: "If L2 norms are used, all returned distances are actually squared distances" (PyRxCore/nanoflann.hpp:3147-3148; metric sums `diff * diff`, PyRxCore/nanoflann.hpp:873-883). The pyi (pyrx/PyGe.pyi:3787-3789) and DS.ARGS (PyRxCore/PyGePoint3dTree.cpp:234) present the second tuple element as plain distances, so e.g. a true distance of 3 is returned as 9. The existing test (tests/test_core/test_PyGe/test_Point3dTree.py:37-48) uses distance 1, where squared == plain, so it masks the defect.
  Proposed fix: Append `std::sqrt(out_dist_sqr.at(idx))` for the returned distances.
