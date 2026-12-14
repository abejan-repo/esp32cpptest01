// Programma CPP 
// due GPIO in INPUT (GPIO 7 e GPIO 8) con resistenza di pull-up interna abilitata
// due GPIO in OUTPUT (GPIO 2 e GPIO 3)
// quando il pin di input cambia stato, l'output corrispondente cambia stato (

#include "driver/gpio.h"
#include "esp_attr.h"

extern "C" void app_main(void)
{
    //GPIO 2 - GPIO 3 - Configurazione pin di USCITA 
    gpio_config_t io_out_conf = {};
    // Nessun interrupt
    io_out_conf.intr_type = GPIO_INTR_DISABLE; 
    // Modalità uscita         
    io_out_conf.mode = GPIO_MODE_OUTPUT;       
    // Maschera bit per GPIO 2 e GPIO 3
    io_out_conf.pin_bit_mask = ((1ULL << GPIO_NUM_2) | (1ULL << GPIO_NUM_3));    
    // Pull-down disabilitato
    io_out_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;   
    // Pull-up disabilitato
    io_out_conf.pull_up_en = GPIO_PULLUP_DISABLE;
    // Applicazione configurazione GPIO
    gpio_config(&io_out_conf);


    //GPIO 7 - GPIO 8 - Configurazione pin di INGRESSO
    gpio_config_t io_in_conf = {};
    // Nessun interrupt
    io_in_conf.intr_type = GPIO_INTR_DISABLE;      
    // Modalità ingresso     
    io_in_conf.mode = GPIO_MODE_INPUT;    
    // Maschera bit per GPIO 7 e GIPIO 8             
    io_in_conf.pin_bit_mask = ((1ULL << GPIO_NUM_7) | (1ULL << GPIO_NUM_8));  
    // Pull-down disabilitato  
    io_in_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;    
    // Pull-up interno ==== ABILITATO ====
    //la resistenza di pull-up interna mantiene il pin a livello alto (HIGH / 1) quando il pulsante è aperto, mentre premendolo verso GND il pin legge livello basso (LOW / 0).
    io_in_conf.pull_up_en = GPIO_PULLUP_ENABLE;   
    // Applicazione configurazione GPIO  
    gpio_config(&io_in_conf);

}


// Funzione eseguita automaticamente dall'hardware 
// quando il pin di input cambia stato (Interrupt)
static void IRAM_ATTR gpio_isr_handler(void* arg)
{
    // Recupera il numero del GPIO che ha scatenato l'interrupt
    gpio_num_t gpioInputTriggered = static_cast<gpio_num_t>(reinterpret_cast<uintptr_t>(arg));

    if (gpioInputTriggered == GPIO_NUM_7) {
        setNewState(GPIO_NUM_7, GPIO_NUM_2, gpio_get_level(gpioInputTriggered));
    } else if (gpioInputTriggered == GPIO_NUM_8) {
        setNewState(GPIO_NUM_8, GPIO_NUM_3, gpio_get_level(gpioInputTriggered));
    }
}

// Funzione per impostare lo stato del pin di output 
// in base allo stato del pin di input
static void setNewState(gpio_num_t gpioInput, gpio_num_t gpioOutput, int newState) {
    // Se l'input è BASSO 
    if (gpio_get_level(gpioInput) == 0) {
        //imposta l'output ad ALTO
        gpio_set_level(gpioOutput, 1);
    } 
    // Se l'input torna ALTO
    else {
        //imposta l'output a BASSO
        gpio_set_level(gpioOutput, 0);
    }
}

