# name of your application
APPLICATION = i2cScan

# If no BOARD is found in the environment, use this default:

BOARD ?= esp32-heltec-lora32-v2

USEMODULE += periph_gpio
USEMODULE += xtimer
USEMODULE += periph_gpio_irq # поддержка прерываний от GPIO
USEMODULE += atomic_utils # атомарный доступ к памяти
USEMODULE += periph_i2c
USEMODULE += ztimer
USEMODULE += ztimer_usec

USEPKG += u8g2

FEATURES_REQUIRED += periph_gpio_irq

# This has to be the absolute path to the RIOT base directory:

RIOTBASE ?= /home/hello-world/riot/RIOT-2025.01

# Comment this out to disable code in RIOT that does safety checking
# which is not needed in a production environment but helps in the
# development process:
DEVELHELP ?= 1

# Change this to 0 show compiler invocation lines by default:
QUIET ?= 1

include $(RIOTBASE)/Makefile.include
