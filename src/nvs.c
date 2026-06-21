#include <stdint.h>
#include <string.h>

#include <hardware/flash.h>
#include <hardware/sync.h>

#include "nvs.h"

const uint8_t *flash_target_contents = (const uint8_t *) (XIP_BASE + FLASH_TARGET_OFFSET);
NVS_STORAGE_T nvs_storage;

void save_to_nvs()
{
  uint8_t buf[FLASH_PAGE_SIZE];
  uint16_t len = sizeof(NVS_STORAGE_T);
  uint32_t ints = save_and_disable_interrupts();
  bool data_written;

  flash_range_erase(FLASH_TARGET_OFFSET, FLASH_SECTOR_SIZE);

  for(uint8_t i = 0; i < (FLASH_SECTOR_SIZE / FLASH_PAGE_SIZE); i++)
  {
    if(len <= (FLASH_PAGE_SIZE * i))     break;

    uint8_t* nvs_ptr = (uint8_t*)&nvs_storage;
    
    if(len < (FLASH_PAGE_SIZE * (i + 1)))
    {
      uint8_t last_page_size = sizeof(NVS_STORAGE_T) - (FLASH_PAGE_SIZE * i);

      memcpy(buf, &nvs_ptr[(FLASH_PAGE_SIZE * i)], last_page_size);
    }
    else
    {
      memcpy(buf, &nvs_ptr[(FLASH_PAGE_SIZE * i)], FLASH_PAGE_SIZE);
    }

    flash_range_program((FLASH_TARGET_OFFSET + (FLASH_PAGE_SIZE * i)), buf, FLASH_PAGE_SIZE);
  }

  restore_interrupts(ints);
}

void read_nvs()
{
  memcpy(&nvs_storage, flash_target_contents, sizeof(NVS_STORAGE_T));
}
