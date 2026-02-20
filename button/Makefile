all : flash

TARGET:=button
ADDITIONAL_C_FILES += ../CH32V003_lib_i2c/lib_i2c.c

TARGET_MCU?=CH32V003
include ../ch32fun/ch32fun/ch32fun.mk

flash : cv_flash
clean : cv_clean