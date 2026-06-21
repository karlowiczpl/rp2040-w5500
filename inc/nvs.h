#pragma once

#include <stdint.h>

#include <hardware/flash.h>

#define FLASH_SIZE_BYTES (2 * 1024 * 1024)
#define FLASH_TARGET_OFFSET (FLASH_SIZE_BYTES - (50 * FLASH_SECTOR_SIZE))

typedef struct
{
  uint8_t ip_addr[4];
  uint8_t gw_addr[4];
  uint8_t mask[4];
  uint8_t static_address_initialise;
  uint8_t module_id;
  uint8_t unique[2];
}NVS_STORAGE_T;

extern NVS_STORAGE_T nvs_storage;

void save_to_nvs();
void read_nvs();
