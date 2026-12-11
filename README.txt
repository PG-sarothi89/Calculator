SMARTCALC - MULTI-FUNCTIONAL CALCULATOR
=======================================
Tagline: Beyond Ordinary Calculations.
Language: C (C11 Standard)

PROJECT OVERVIEW
----------------
SmartCalc is a modular, menu-driven C console application combining:
  1. Mathematical Calculator (basic arithmetic, power/sqrt, percentage,
     factorial, GCD/LCM, prime checker, trigonometry, logarithms)
  2. Health Calculator (BMI, Mifflin-St Jeor BMR, TDEE, healthy weight
     range estimate, daily water intake estimate)
  3. Unit Converter (length, mass, temperature, area, volume, time,
     speed, decimal SI and binary IEC digital storage)
  4. Persistent Calculation History (saved to data/history.txt)
  5. About SmartCalc

FILE STRUCTURE
--------------
  include/
    converter.h        Unit converter declarations and unit IDs
    health.h           Health calculation declarations and limits
    history.h          Calculation history API and file path macro
    input.h            Safe line-based input validation declarations
    mathematical.h     Mathematical functions and constants
    utils.h            Shared number formatting helper declarations
  src/
    main.c             Main menu, navigation, About screen
    input.c            Safe line-based input validation (fgets/strtoll/strtod)
    mathematical.c     Mathematical functions and submenu
    health.c           Health calculations, disclaimers, and submenu
    converter.c        Centralized unit factor tables, temperature, and submenu
    history.c          File-backed history save, view, and clear operations
    utils.c            Shared formatting helpers
  tests/
    test_smartcalc.c   Automated unit test suite
  data/
    history.txt        Persistent calculation history log
  docs/
    SmartCalc_Detailed_Project_Plan_v1.1.txt  Project design plan
  SmartCalc.cbp        Code::Blocks project file (Build & Run with F9)
  build_and_run.bat    One-click Windows build & run script
  run_tests.bat        Automated unit test build & run script

CODE::BLOCKS USAGE
------------------
  Open `SmartCalc.cbp` in Code::Blocks and press F9 (Build and Run).
  The working directory is configured to the project root so `data/history.txt`
  works automatically.

ONE-CLICK BUILD AND RUN (WINDOWS CMD)
-------------------------------------
  Double-click `build_and_run.bat` (or run `.\build_and_run.bat` in a terminal).
  It locates GCC, compiles the C11 project with strict warnings enabled into
  `build\smartcalc.exe`, ensures the `data` directory exists, and runs SmartCalc.

MANUAL BUILD COMMAND (GCC)
--------------------------
  mkdir build data
  gcc -std=c11 -Wall -Wextra -pedantic -Werror -O2 -Iinclude src/main.c src/input.c src/mathematical.c src/health.c src/converter.c src/history.c src/utils.c -o build/smartcalc -lm
  ./build/smartcalc

KNOWN LIMITATIONS
-----------------
  - Menu-driven interface (no general algebraic expression parser in v1.0).
  - Factorials are supported up to 20! (64-bit unsigned integer limit).
  - Health calculations are educational estimates only and not medical advice.
  - Persistent history expects the `data/` directory to be writable relative
    to the current working directory.
