# ==============================================================
#   SCAE — Smart City Algorithm Engine
#   Makefile for Windows (MinGW / mingw32-make)
#
#   Kaise chalao:
#     mingw32-make        → scae.dll banega (default)
#     mingw32-make dll    → explicitly dll banao
#     mingw32-make test   → unit tests chalao
#     mingw32-make clean  → sab saaf karo
#     mingw32-make info   → dekho kaun se files compile hongi
# ==============================================================


# --------------------------------------------------------------
#   Compiler aur flags
#   gcc use karo (MinGW wala) — Visual Studio ka MSVC nahi!
#   -O2        : speed optimize karo — slow algorithms aur slow bhi mat banao
#   -Wall      : saari warnings dikhao — ignorant mat raho
#   -Wextra    : extra warnings bhi — production-grade code chahiye
#   -fPIC      : Position Independent Code — DLL ke liye ZARURI hai
#   -I.        : root folder bhi include path mein — scae.h yahan hai
# --------------------------------------------------------------
CC      = gcc
CFLAGS  = -O2 -Wall -Wextra -fPIC -I.
LDFLAGS = -lm
# -lm : math library link karo — sqrt, log wagera scae mein use hota hai


# --------------------------------------------------------------
#   Output files — Windows pe .dll hota hai, Linux pe .so
#   Yahan hum Windows pe hain toh .dll banayenge
#   Python ctypes yahi file load karega: ctypes.CDLL("scae.dll")
# --------------------------------------------------------------
DLL_NAME     = scae.dll
TEST_RUNNER  = test_runner.exe


# --------------------------------------------------------------
#   Source files — WILDCARD MAGIC!
#   scae-algorithms/ ke andar jo bhi .c file hai, sab pick ho
#   jayegi automatically. Naya algorithm add karo? Bas file
#   daalo folder mein — Makefile edit karne ki zarurat nahi!
# --------------------------------------------------------------
ALGO_DIR  = scae-algorithms
SRCS      = $(wildcard $(ALGO_DIR)/*.c)

# Har .c file ke liye ek .o object file banega same folder mein
OBJS      = $(SRCS:.c=.o)


# --------------------------------------------------------------
#   Test files
#   Tests baad mein aayenge — abhi sirf path define kar do
# --------------------------------------------------------------
TEST_DIR  = tests
TEST_SRC  = $(TEST_DIR)/test_unit1.c


# ==============================================================
#   TARGET: all  (DEFAULT)
#   Sirf `make` ya `mingw32-make` chalao — yeh pehle chalega
#   Bass DLL banana hai by default — simple rakho!
# ==============================================================
.PHONY: all
all: $(DLL_NAME)
	@echo.
	@echo [SCAE] Build complete! $(DLL_NAME) ready hai Python ke liye.
	@echo.


# ==============================================================
#   TARGET: dll
#   scae.dll banao — Python ctypes is file ko load karega!
#   Saare .o files ko ek shared library mein pack karo.
#
#   -shared      : yeh DLL/shared library banega, executable nahi
#   $^           : saare prerequisites (matlab saare .o files)
#   $@           : target ka naam (matlab scae.dll)
# ==============================================================
.PHONY: dll
dll: $(DLL_NAME)

$(DLL_NAME): $(OBJS)
	@echo.
	@echo [SCAE] Linking $(DLL_NAME) — $(words $(OBJS)) object files jod rahe hain...
	$(CC) -shared -o $@ $^ $(LDFLAGS)
	@echo [SCAE] $(DLL_NAME) ban gaya!


# ==============================================================
#   PATTERN RULE: .c → .o
#   Har .c file ko compile karo object file mein.
#   Yeh sab .c files compile honge — naya file add karo toh
#   automatically pick ho jayega, Makefile chhona nahi padega!
#
#   $<  : pehla prerequisite (source .c file)
#   $@  : target (.o file)
# ==============================================================
$(ALGO_DIR)/%.o: $(ALGO_DIR)/%.c scae.h
	@echo [CC] Compiling $< ...
	$(CC) $(CFLAGS) -c $< -o $@


# ==============================================================
#   TARGET: test
#   Unit test compile karo aur chalao.
#   test_unit1.c ko scae.dll ke saath link karke test_runner.exe
#   banao, phir seedha chala do!
#
#   Note: scae.dll same directory mein hona chahiye run ke waqt.
#   Agar "DLL not found" aaye toh: set PATH=%PATH%;. (cmd mein)
# ==============================================================
.PHONY: test
test: $(DLL_NAME) $(TEST_SRC)
	@echo.
	@echo [SCAE] Test compile ho raha hai...
	$(CC) $(CFLAGS) -o $(TEST_RUNNER) $(TEST_SRC) scae.dll $(LDFLAGS)
	@echo [SCAE] Tests chal rahe hain...
	@echo ----------------------------------------
	./$(TEST_RUNNER)
	@echo ----------------------------------------
	@echo [SCAE] Tests khatam!


# ==============================================================
#   TARGET: test2
#   Unit 2 tests — sorting algorithms ka test suite chalao.
#   test_unit2.c ko scae.dll ke saath link karke test_runner2.exe
#   banao, phir seedha chala do!
# ==============================================================
.PHONY: test2
test2: $(DLL_NAME) tests/test_unit2.c
	@echo.
	@echo [SCAE] Unit 2 test compile ho raha hai...
	$(CC) $(CFLAGS) -o test_runner2.exe tests/test_unit2.c scae.dll $(LDFLAGS)
	@echo [SCAE] Unit 2 tests chal rahe hain...
	@echo ----------------------------------------
	./test_runner2.exe
	@echo ----------------------------------------
	@echo [SCAE] Unit 2 tests khatam!


# ==============================================================
#   TARGET: test3
#   Unit 3 tests — graph algorithms ka test suite chalao.
# ==============================================================
.PHONY: test3
test3: $(DLL_NAME) tests/test_unit3.c
	@echo.
	@echo [SCAE] Unit 3 test compile ho raha hai...
	$(CC) $(CFLAGS) -o test_runner3.exe tests/test_unit3.c scae.dll $(LDFLAGS)
	@echo [SCAE] Unit 3 tests chal rahe hain...
	@echo ----------------------------------------
	./test_runner3.exe
	@echo ----------------------------------------
	@echo [SCAE] Unit 3 tests khatam!


# ==============================================================
#   TARGET: test4
#   Unit 4 tests — greedy algorithms ka test suite chalao.
# ==============================================================
.PHONY: test4
test4: $(DLL_NAME) tests/test_unit4.c
	@echo.
	@echo [SCAE] Unit 4 test compile ho raha hai...
	$(CC) $(CFLAGS) -o test_runner4.exe tests/test_unit4.c scae.dll $(LDFLAGS)
	@echo [SCAE] Unit 4 tests chal rahe hain...
	@echo ----------------------------------------
	./test_runner4.exe
	@echo ----------------------------------------
	@echo [SCAE] Unit 4 tests khatam!


# ==============================================================
#   TARGET: test5
#   Unit 5 tests — hashing and string matching chalao.
# ==============================================================
.PHONY: test5
test5: $(DLL_NAME) tests/test_unit5.c tests/test_unit5_np.c
	@echo.
	@echo [SCAE] Unit 5 test compile ho raha hai...
	$(CC) $(CFLAGS) -o test_runner5.exe tests/test_unit5.c tests/test_unit5_np.c scae.dll $(LDFLAGS)
	@echo [SCAE] Unit 5 tests chal rahe hain...
	@echo ----------------------------------------
	./test_runner5.exe
	@echo ----------------------------------------
	@echo [SCAE] Unit 5 tests khatam!





# ==============================================================
#   TARGET: clean
#   Sab saaf karo — .o files, DLL, aur test runner.
#   "make clean && make" — fresh build ke liye yeh shortcut hai!
#
#   Windows pe `del` use hota hai (rm nahi) — CMD compatible
#   /Q = quietly delete (confirmation mat maango)
#   /F = force delete (read-only files bhi)
#   2>nul = error message chhupao agar file exist na kare
# ==============================================================
.PHONY: clean
clean:
	@echo [SCAE] Cleaning up — sab purana saaf ho raha hai...
	-del /Q /F $(DLL_NAME)          2>nul
	-del /Q /F $(TEST_RUNNER)       2>nul
	-del /Q /F test_runner2.exe     2>nul
	-del /Q /F test_runner3.exe     2>nul
	-del /Q /F test_runner4.exe     2>nul
	-del /Q /F test_runner5.exe     2>nul
	-del /Q /F $(ALGO_DIR)\*.o      2>nul
	@echo [SCAE] Clean ho gaya! Ab fresh build kar sakte ho.


# ==============================================================
#   TARGET: info
#   Debug ke liye — dekho kaun si files compile hongi.
#   Agar naya .c file add kiya aur sure nahi ki pick hua ya
#   nahi, toh `mingw32-make info` chalao.
# ==============================================================
.PHONY: info
info:
	@echo.
	@echo === SCAE Build Info ===
	@echo.
	@echo Compiler    : $(CC)
	@echo CFLAGS      : $(CFLAGS)
	@echo LDFLAGS     : $(LDFLAGS)
	@echo Output DLL  : $(DLL_NAME)
	@echo Test Runner : $(TEST_RUNNER)
	@echo.
	@echo Algorithm source files ($(words $(SRCS)) total):
	@echo $(SRCS)
	@echo.
	@echo Object files jo banenge ($(words $(OBJS)) total):
	@echo $(OBJS)
	@echo.
	@echo Test source : $(TEST_SRC)
	@echo.
