# libcrealitycloud.so — cloud material sync (evidence 2026-06-05)
## material endpoint + hosts
1009:/api/cxy/v2/slice/profile/official/material/printerParameter
1016:https://www.crealitycloud.cn/product
1017:https://api.crealitycloud.cn
1023:https://api.crealitycloud.com
1029:https://admin-pre.crealitycloud.cn
1031:https://admin-pre.crealitycloud.com
1033:http://api-dev.crealitycloud.cn
## material functions (mangled)
1360:include/internal/userMaterial.hpp:195
1361:userMaterials userId:%llu
1362:include/internal/userMaterial.hpp:125
1363:userMaterials matPath:%s
1364:include/internal/userMaterial.hpp:135
1366:userMaterials:%s
1367:include/internal/userMaterial.hpp:138
1368:include/internal/userMaterial.hpp:141
1369:include/internal/userMaterial.hpp:148
1371:include/internal/userMaterial.hpp:154
1373:include/internal/userMaterial.hpp:157
1375:include/internal/userMaterial.hpp:59
1378:userMaterials count:%d
1379:include/internal/userMaterial.hpp:71
1382:include/internal/userMaterial.hpp:81
1384:include/internal/userMaterial.hpp:82
1387:include/internal/userMaterial.hpp:89
1389:include/internal/userMaterial.hpp:108
1392:userMaterial.json
1394:include/internal/userMaterial.hpp:33
1396:include/internal/userMaterial.hpp:37
1398:include/internal/userMaterial.hpp:44
1399:userMaterials matList:%x file:%s
139:_Z32crealitycloud_get_user_materialsRKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEE
1400:include/internal/userMaterial.hpp:49
140:_ZN12cloudManager16getUserMaterialsERKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEE
519:_ZN10httpServer20HttpGetUserMaterialsENSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEERKS5_S7_
712:_ZN12userMaterial22getPrinterTypeFromFileB5cxx11Ev
723:_ZN12userMaterial14getPrinterTypeB5cxx11Ev
733:_ZN12userMaterialD2Ev
734:_ZN12userMaterialD1Ev
737:_ZN12userMaterial17deleteNoExsitMatsERSt3mapINSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEEP11json_objectSt4lessIS6_ESaISt4pairIKS6_S8_EEE
740:_ZN12userMaterial18parseUserMaterialsEP11json_object
742:_ZN12userMaterial16getUserMaterialsB5cxx11Ev
747:_ZN12userMaterialC2ERKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEE
749:_ZN12userMaterialC1ERKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEE
83:_Z27crealitycloud_get_materialsRNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEE
85:_ZN10httpServer16HttpGetMaterialsERNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEE
## throttle/retry handling search result
  429/throttle/retry/backoff in libcrealitycloud.so:  0 matches
  429/throttle/retry in app/master/web-server:        21
