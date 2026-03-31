

#include "rex.h"
// Info
// P4  WT99P4C5 LAN moved to lan.cpp
//






/*
 * SPDX-FileCopyrightText: 2023-2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Unlicense OR CC0-1.0
 */
#ifdef ZTZTERRTE
#include <string.h>
#include <esp_private/wifi.h>
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "esp_system.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "eppp_link.h"
#include "esp_wifi_remote.h"
#define CONFIG_EPPP_LINK_DEVICE_SDIO 1

void station_over_eppp_channel(void *arg);

void wifi_main(void)
{
        // to be done
    ESP_LOGI(TAG, "[APP] Startup..");
    ESP_LOGI(TAG, "[APP] Free memory: %" PRIu32 " bytes", esp_get_free_heap_size());
    ESP_LOGI(TAG, "[APP] IDF version: %s", esp_get_idf_version());

    ESP_ERROR_CHECK(nvs_flash_init());
    ESP_ERROR_CHECK(esp_netif_init());
    esp_event_loop_create_default();

    /* Sets up the default EPPP-connection
     */
    eppp_config_t config = EPPP_DEFAULT_CLIENT_CONFIG();
#if CONFIG_EPPP_LINK_DEVICE_SDIO
    config.transport = EPPP_TRANSPORT_SDIO;
    config.sdio.is_host = true;
 #elif CONFIG_EPPP_LINK_DEVICE_UART
    config.transport = EPPP_TRANSPORT_UART;
    config.uart.tx_io = CONFIG_EXAMPLE_UART_TX_PIN;
    config.uart.rx_io = CONFIG_EXAMPLE_UART_RX_PIN;
    config.uart.baud = CONFIG_EXAMPLE_UART_BAUDRATE;
#elif CONFIG_EPPP_LINK_DEVICE_ETH
    config.transport = EPPP_TRANSPORT_ETHERNET;
#else
     config.transport = EPPP_TRANSPORT_SPI;
    config.spi.is_master = true;
    config.spi.host = CONFIG_EXAMPLE_SPI_HOST;
    config.spi.mosi = CONFIG_EXAMPLE_SPI_MOSI_PIN;
    config.spi.miso = CONFIG_EXAMPLE_SPI_MISO_PIN;
    config.spi.sclk = CONFIG_EXAMPLE_SPI_SCLK_PIN;
    config.spi.cs = CONFIG_EXAMPLE_SPI_CS_PIN;
    config.spi.intr = CONFIG_EXAMPLE_SPI_INTR_PIN;
    config.spi.freq = CONFIG_EXAMPLE_SPI_FREQUENCY;
#endif
    esp_netif_t *eppp_netif = eppp_connect(&config);
    if (eppp_netif == NULL) {
        ESP_LOGE(TAG, "Failed to connect");
        return ;
    }
    // Setup global DNS
    esp_netif_dns_info_t dns;
    //dns.ip.u_addr.ip4.addr = esp_netif_htonl("192.168.2.2");
    dns.ip.type = ESP_IPADDR_TYPE_V4;
    ESP_ERROR_CHECK(esp_netif_set_dns_info(eppp_netif, ESP_NETIF_DNS_MAIN, &dns));

    // Initialize console REPL
    //ESP_ERROR_CHECK(console_cmd_init());

    printf("\n =======================================================\n");
    printf(" |       Steps to Test EPPP-host bandwidth             |\n");
    printf(" |                                                     |\n");
    printf(" |  1. Wait for the ESP32 to get an IP                 |\n");
    printf(" |  2. Server: 'iperf -u -s -i 3' (on host)            |\n");
    printf(" |  3. Client: 'iperf -u -c SERVER_IP -t 60 -i 3'      |\n");
    printf(" |                                                     |\n");
    printf(" =======================================================\n\n");



    // Register the ping command
  //  ESP_ERROR_CHECK(console_cmd_ping_register());
    // start console REPL
  //  ESP_ERROR_CHECK(console_cmd_start());

#ifdef CONFIG_EXAMPLE_WIFI_OVER_EPPP_CHANNEL
    station_over_eppp_channel(eppp_netif);
#endif

}


/*void wifi_main(void)
{
    //Initialize NVS
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    ESP_ERROR_CHECK(esp_netif_init());
    esp_event_loop_create_default();
    esp_netif_create_default_wifi_sta();

   // server_init();
}
*/

#if blabla
#include <string.h>
#include "sdkconfig.h"
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_err.h"
#include "esp_log.h"
#include "esp_check.h"
#include "esp_spiffs.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_mipi_dsi.h"
#include "esp_ldo_regulator.h"
#include "esp_vfs_fat.h"
#include "usb/usb_host.h"
#include "sd_pwr_ctrl_by_on_chip_ldo.h"
#include "bsp/wt99p4c5_s1_board.h"
#include "bsp/display.h"
#include "bsp/touch.h"
//#include "bsp_err_check.h"
#include "esp_codec_dev_defaults.h"
#include "esp_eth_driver.h"
#include "esp_eth_netif_glue.h"
#include "esp_netif.h"
#include "esp_event.h"


static const char *TAG = "WT99P4C5_S1_BOARD";
static esp_eth_handle_t eth_handle = NULL;
static esp_eth_netif_glue_handle_t glue = NULL;
static esp_netif_t *eth_netif = NULL;

static void eth_event_handler(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data)
{
    uint8_t mac_addr[6] = {0};
    /* we can get the ethernet driver handle from event data */
    esp_eth_handle_t eth_handle = *(esp_eth_handle_t *)event_data;

    switch (event_id) {
        case ETHERNET_EVENT_CONNECTED:
            esp_eth_ioctl(eth_handle, ETH_CMD_G_MAC_ADDR, mac_addr);
            ESP_LOGI(TAG, "Ethernet Link Up");
            ESP_LOGI(TAG, "Ethernet HW Addr %02x:%02x:%02x:%02x:%02x:%02x", mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);
            break;
        case ETHERNET_EVENT_DISCONNECTED:
            ESP_LOGI(TAG, "Ethernet Link Down");
            break;
        case ETHERNET_EVENT_START:
            ESP_LOGI(TAG, "Ethernet Started");
            break;
        case ETHERNET_EVENT_STOP:
            ESP_LOGI(TAG, "Ethernet Stopped");
            break;
        default:
            break;
    }
}

/** Event handler for IP_EVENT_ETH_GOT_IP */
static void got_ip_event_handler(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data)
{
    ip_event_got_ip_t *event = (ip_event_got_ip_t *)event_data;
    const esp_netif_ip_info_t *ip_info = &event->ip_info;

    ESP_LOGI(TAG, "Ethernet Got IP Address");
    ESP_LOGI(TAG, "~~~~~~~~~~~");
    ESP_LOGI(TAG, "ETHIP:" IPSTR, IP2STR(&ip_info->ip));
    ESP_LOGI(TAG, "ETHMASK:" IPSTR, IP2STR(&ip_info->netmask));
    ESP_LOGI(TAG, "ETHGW:" IPSTR, IP2STR(&ip_info->gw));
    ESP_LOGI(TAG, "~~~~~~~~~~~");
}

#define CONFIG_BSP_ETH_PHY_ADDR 0
#define CONFIG_BSP_ETH_MDC_GPIO 31
#define CONFIG_BSP_ETH_MDIO_GPIO 52
#define CONFIG_BSP_ETH_PHY_RST_GPIO 51

void P4_network_init()
{
  bsp_eth_init();
}

esp_err_t bsp_eth_init(void)
{
    esp_err_t ret = ESP_OK;

    esp_netif_init();
    esp_event_loop_create_default();

    eth_mac_config_t mac_config = ETH_MAC_DEFAULT_CONFIG();
    eth_phy_config_t phy_config = ETH_PHY_DEFAULT_CONFIG();

    phy_config.phy_addr = CONFIG_BSP_ETH_PHY_ADDR;
    phy_config.reset_gpio_num = CONFIG_BSP_ETH_PHY_RST_GPIO;
    // Init vendor specific MAC config to default
    eth_esp32_emac_config_t esp32_emac_config = ETH_ESP32_EMAC_DEFAULT_CONFIG();
    // Update vendor specific MAC config based on board configuration
    esp32_emac_config.smi_gpio.mdc_num = CONFIG_BSP_ETH_MDC_GPIO;
    esp32_emac_config.smi_gpio.mdio_num = CONFIG_BSP_ETH_MDIO_GPIO;

    esp_eth_mac_t *mac = esp_eth_mac_new_esp32(&esp32_emac_config, &mac_config);
    esp_eth_phy_t *phy = esp_eth_phy_new_ip101(&phy_config);
    esp_eth_config_t config = ETH_DEFAULT_CONFIG(mac, phy);
    esp_eth_driver_install(&config, &eth_handle);

    esp_netif_config_t cfg = ESP_NETIF_DEFAULT_ETH();
    eth_netif = esp_netif_new(&cfg);
    glue = esp_eth_new_netif_glue(eth_handle);
    esp_netif_attach(eth_netif, glue);
    

    ESP_ERROR_CHECK(esp_event_handler_register(ETH_EVENT, ESP_EVENT_ANY_ID, &eth_event_handler, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_ETH_GOT_IP, &got_ip_event_handler, NULL));

    ESP_ERROR_CHECK(esp_eth_start(eth_handle));
    return ESP_OK;

/*
    if (eth_handle != NULL) {
        esp_eth_driver_uninstall(eth_handle);
    }
    return ret;*/
}

esp_eth_handle_t bsp_eth_get_handle(void)
{
    return eth_handle;
}

void bsp_eth_deinit(void)
{
    esp_eth_stop(eth_handle);
    esp_eth_del_netif_glue(glue);
    esp_netif_destroy(eth_netif);
    esp_netif_deinit();

    esp_eth_mac_t *mac = NULL;
    esp_eth_phy_t *phy = NULL;
    esp_eth_get_mac_instance(eth_handle, &mac);
    esp_eth_get_phy_instance(eth_handle, &phy);
    esp_eth_driver_uninstall(eth_handle);
    if (mac) {
        mac->del(mac);
    }
    if (phy) {
        phy->del(phy);
    }

    ESP_ERROR_CHECK(esp_event_handler_unregister(IP_EVENT, IP_EVENT_ETH_GOT_IP, got_ip_event_handler));
    ESP_ERROR_CHECK(esp_event_handler_unregister(ETH_EVENT, ESP_EVENT_ANY_ID, eth_event_handler));
    ESP_ERROR_CHECK(esp_event_loop_delete_default());

    eth_handle = NULL;
    glue = NULL;
    eth_netif = NULL;
}
#endif

#endif