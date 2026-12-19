# Локальная проверка

CPU: AMD Ryzen 5 3600 6-Core Processor. Windows 10.0.26200, SDK 10.0.22621.0.
CMake 4.5.1; Visual Studio 18 2026; MSVC 19.52.37032.0; C++17.
Python 3.14.7, pandas 3.0.6, matplotlib 3.11.2. Google Test v1.17.0 загружен с согласия пользователя.

Выполнены команды:
```powershell
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```
После добавления двух тестов обе сборки и оба ctest повторены; 16/16 в каждой конфигурации. Логи рядом. Флаги из vcxproj — compiler-flags.txt.

Проверка исходника: три сравнения упорядочивают первый, средний и последний элементы. После переноса медианы на first+1 последний ограничивает левое сканирование; pivot ограничивает правое. Указатели остаются внутри массива. При n=3 сканирование не выполняется, right=pivot. Равные элементы не задерживают продвижение указателей. В рекурсивный вызов передаётся threshold; рекурсивна меньшая часть, большая обрабатывается циклом. При threshold=0 ветка insertionSort недостижима. Требуется строгий слабый порядок компаратора.

StandaloneCheck перебирает все последовательности из трёх значений до длины 10 при порогах 0,2,16,48. Новые GTest проверяют миллион элементов, границы threshold-1/threshold/threshold+1 и сохранение точных адресов unique_ptr при разных порогах. Sort.h не изменялся. PDF не найден. Каталог не является Git-репозиторием.

Замеры запускаются последовательно:
```powershell
foreach ($type in @('int','string','record')) {
 foreach ($mode in @('cross','compare','tune')) {
  & build/Release/SortBenchmark.exe $mode $type smoke | Set-Content -Encoding ascii "local-results/smoke/${mode}_${type}.csv"
 }
}
foreach ($type in @('int','string','record')) {
 foreach ($mode in @('cross','compare','tune')) {
  & build/Release/SortBenchmark.exe $mode $type | Set-Content -Encoding ascii "local-results/full/${mode}_${type}.csv"
 }
}
```
Измерения без санитайзеров. Источники внутри каждого пакета идентичны для сравниваемых алгоритмов; генераторы фиксированы. Старый и новый алгоритмы отличаются одновременно partition и обработкой n=2: compare не позволяет приписать выигрыш только ограничителям.

## Результат и рекомендация

Все 9 smoke и 9 полных запусков завершились. Каждый полный cross содержит 61 320 строк, compare — 900, tune — 5 400. Проверка по полному декартову произведению ключей подтвердила ровно 15 повторов (0–14) на комбинацию, без дубликатов и пропусков, с положительными временами.

Повторены полные cross int и tune int той же программой Release. При первом проходе медиана чистой QuickSort меньше медианы InsertionSort при всех n от 29 до 512, при повторе — от 27 до 512. При n=27–28 в повторе разница медиан меньше 1 нс/массив и IQR перекрываются. При n=30 в первом проходе InsertionSort 146,6 [143,40; 155,45], QuickSort 124,9 [121,15; 129,45]. В повторе соответственно 146,8 [145,55; 151,25] и 124,2 [121,95; 126,45] нс/массив. Скобки содержат Q1 и Q3. Переход 27–29, воспроизводимое разделение IQR при n=30.

Подтверждённый рабочий порог — **32**. Для каждого типа и прохода поделили медиану каждого порога на лучшую медиану при тех же размере и распределении и усреднили по 20 случаям с равными весами. Меньшее число лучше. Эта метрика не моделирует конкретный профиль нагрузки.

| Набор | 28 | 32 | 40 | 48 |
|---|---:|---:|---:|---:|
| int, первый | 1,3222 | 1,1826 | 1,1753 | 1,1792 |
| int, повтор | 1,3170 | 1,1765 | 1,1789 | 1,1755 |
| string | 1,3821 | 1,2605 | 1,2528 | 1,2654 |
| record | 1,1989 | 1,1290 | 1,1502 | 1,1675 |

Пороги 32–48 близки для int. При reverse для n=1024 IQR у всех трёх перекрываются в обоих проходах. Для больших reverse int в измеренном диапазоне порог 128 быстрее, но при n=64 приводит к сортировке вставками всего исходного массива и сильно проигрывает. Cross сравнивает сортировку целых исходных массивов. В tune распределение элементов в листьях уже зависит от partition, а порог влияет на число разбиений. Поэтому точка пересечения и рабочий порог отвечают на разные вопросы.

В compare отношение медиан старая/новая по 20 случаям имеет медиану 1,051 (int), 1,130 (string), 1,111 (record). На reverse int новая чистая QuickSort медленнее во всех пяти измеренных размерах. При n=16384 медианы составляют 120 450 и 151 875 нс/массив соответственно. Это сравнение двух реализаций целиком, без раздельной оценки вклада partition и ветки n=2.

Debug 17/17 и Release 17/17 после добавления теста длинных строк. CMakeCache задаёт общие флаги /DWIN32 /D_WINDOWS /GR /EHsc, Debug /Zi /Ob0 /Od /RTC1, Release /O2 /Ob2 /DNDEBUG, проект задаёт /std:c++17. ASan x86 остановился на LNK1104, отсутствует clang_rt.asan_dynamic_runtime_thunk-i386.lib. Поставляемой библиотеки ASan x64 не обнаружено. Установленный MSVC не предоставляет UBSan. Измерения проведены в обычном x64 Release.

Дополнительные команды:
~~~powershell
foreach ($mode in @('cross','tune')) {
 & build/Release/SortBenchmark.exe $mode int | Set-Content -Encoding ascii "local-results/repeat/${mode}_int.csv"
}
python local-results/validate.py
python local-results/analyze.py
foreach ($dir in @('full','smoke','repeat')) {
 python benchmark/plot.py "local-results/$dir"
}
foreach ($config in @('Debug','Release')) {
 cmake --build build --config $config
 ctest --test-dir build -C $config --output-on-failure
}
cmake -S . -B build-asan -A Win32 '-DCMAKE_CXX_FLAGS=/fsanitize=address /Zi' '-DCMAKE_EXE_LINKER_FLAGS=/INCREMENTAL:NO' '-DFETCHCONTENT_SOURCE_DIR_GOOGLETEST=D:/ITMO/ALGORITHM/QuickSort_final/build/_deps/googletest-src'
~~~

## Финальная проверка с порогом 32

После подтверждения поменяли константу в Sort.h. Проверки границ читают константу и покрывают 31, 32 и 33 элемента, в том числе для длинных строк. В обеих конфигурациях прошли **17 из 17** проверок (16 Google Test и StandaloneCheck).

~~~powershell
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
python -m pip install plotly
foreach ($dir in @('full','repeat','smoke')) {
 python benchmark/plot.py "local-results/$dir" --threshold 32 --interactive
}
~~~

Логи: [Debug](test-threshold32-Debug.log) и [Release](test-threshold32-Release.log). Компилятор MSVC **19.52.37032.0**, x64, C++17. Debug использует `/Zi /Ob0 /Od /RTC1`, Release использует `/O2 /Ob2 /DNDEBUG`.

[Главный график](full/cross_int_reverse.html) и [повтор](repeat/cross_int_reverse.html) показывают InsertionSort и чистую QuickSort на reverse int при n=2–64 в нс/массив, с IQR, полосой пересечения 27–29 и отметкой порога 32. Каждый интерактивный HTML использует локальный `plotly.min.js` (Plotly 7.2.0). Масштабирование доступно выделением области или колесом мыши. Всего сохранено 80 HTML и 80 PNG.

SHA-256 всех 20 сырых CSV до и после построения совпали. Контрольные суммы записаны в [raw-sha256.csv](raw-sha256.csv). Дополнительные замеры для финальной правки не запускались.
