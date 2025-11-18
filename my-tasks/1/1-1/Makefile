# name of your application
APPLICATION = myLamp

# If no BOARD is found in the environment, use this default:
#BOARD ?= unwd-range-l1-r3
BOARD ?= esp32-heltec-lora32-v2

USEMODULE += periph_gpio
USEMODULE += xtimer

# This has to be the absolute path to the RIOT base directory:
# RIOTBASE ?= $(CURDIR)/../../..

RIOTBASE ?= /home/hello-world/2025-riot/RIOT-2025.01

# Comment this out to disable code in RIOT that does safety checking
# which is not needed in a production environment but helps in the
# development process:
DEVELHELP ?= 1

# Change this to 0 show compiler invocation lines by default:
QUIET ?= 1

include $(RIOTBASE)/Makefile.include
