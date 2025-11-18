# приложение
APPLICATION = lora-exam1

# плата
BOARD ?= unwd-range-l1-r3

# путь к RIOT
RIOTBASE ?= $(CURDIR)/../../../..

USEMODULE += xtimer
USEMODULE += opt3001
USEPKG += cayenne-lpp

# лора стек
USEMODULE += sx127x
USEPKG += semtech-loramac
USEMODULE += semtech_loramac_rx
USEMODULE += crypto

# AES для loramac
CFLAGS += -DCRYPTO_AES

# радио
DRIVER ?= sx1276
CFLAGS += -DSX127X_USE_TX_SWITCH

# регион лора
LORA_REGION ?= RU864
CFLAGS += -DDISABLE_LORAMAC_DUTYCYCLE
CFLAGS += -DLORAWAN_DONT_USE_FPORT
CFLAGS += -DDEBUG_ASSERT_VERBOSE

DEVELHELP ?= 1
QUIET ?= 1

include $(RIOTBASE)/Makefile.include
