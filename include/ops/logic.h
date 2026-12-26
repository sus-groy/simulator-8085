#pragma once
#include <stdint.h>
#include <stdbool.h>
#include "executor/cpu/registers.h"
#include "executor/vm.h"

uint8_t resolve_register(const char);
void ana(VM *, const RegisterType);
void ora(VM *, const RegisterType);
void xra(VM *, const RegisterType);
void ani(VM *, uint8_t);
void ori(VM *, uint8_t);
void xri(VM *, uint8_t);
void cma(VM *);