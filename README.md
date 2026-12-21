
## Demo-OLED

A Demo of OLED Screen, which includes a white LED, a switch to the white LED and an OLED screen.


## Devices & Pins

- ### `White_LED`: A white LED.

  - ### Pins:
  
    - #### From `GPIO_C_PIN_13`:
      - #### No-pull output mode;
      - #### 3.3V output.

    - #### To `GND`


- ### `Switch`: A switch for the `White_LED`.

  - ### Pins:
  
    - #### From `GPIO_B_PIN_15`:
      - #### Pull-down input mode;
      - #### 3.3V input.

    - #### To `VCC`

- ### `OLED`: An OLED screen.

  - ### Pins:
    - #### Clock `GPIO_B_PIN_6`:
      - #### Alternate-function open-drain mode;
      - #### SCL, the clock;

    - #### Data `GPIO_B_PIN_7`:
      - #### Alternate-function open-drain mode;
      - #### SDA, the serial-wire data.

    - #### 3.3V `VCC`

    - #### `GND`