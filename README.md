# re: parking sensor protocol
Example PlatformIO program to interface with cheap chinese parking sensors.

## Hardware

> [!IMPORTANT]  
> These devices may look very similiar outside, but can contain vastly differing electronics inside. The code in this repository may work out of the box or require some tweaks or more work.

Target device to interface with:  

![Device case](docs/casing.png "Device case")
![PCB](docs/pcb.png "PCB")

This and many similiar products appear on shopping websites under the name *parking sensor kit*. The kit usually contains 2-8 parking sensors, a controller board like above and a buzzer or/and a display.  

## Idea

This type of parking sensor kits report the proximity values from all sensors to user via a buzzer or a display. In the second case, the displays usually show the proximity value as a number and in some versions even show the direction in which the closest sensor is facing.  

From the observation above, we can conclude that the controller must report at least something more than just *close* or *far* (*buzz* or *not buzz*) to the display. After examining the wire that carries the signal to the display, it appeared that only 3 pins out of the 4 pin plug are connected. Two of which carry power and the third one carries signal.  

After hooking up the signal to an oscilloscope, it can be observed that the device emits *chains* of bits, at a frequency that does not exceed couple kHz. Each *chain* starts with a high state for (in my case) eight periods of transmission speed and contains roughly ≈48 bits.  

This type of transmission can easily be captured by low cost microcontrollers, like ATmega328P which has been used as an example in this repository.

> [!CAUTION]
> In the case of device mentioned in this article, the transmission signal reached voltages way above safe limits for ordinary microcontrollers *(>5V)*. Before these devices could be hooked up, it is mandatory to verify whether the voltages are rated for the microcontroller.

> [!TIP]
> A simple voltage divider can be used if the voltages exceed 5V/3.3V

## Protocol

The device sends *frames* which contain roughly 48 bits. After testing various combinations of sensors connected/not connected, in close proximity to a wall, etc. this table of indices could be created.

| Index of bit in frame | Purpose               | Note                                                |
| --------------------- | --------------------- | --------------------------------------------------- |
| `frame[18]`           | Sensor address bit 1  | Device sends frames while cycling through addresses |
| `frame[21]`           | Sensor address bit 2  |                                                     |
| `frame[43]`           | Sensor connected flag | Value is inverted                                   |
| `frame[26]`           | Proximity: FAR        | Farther proximity flags override nearer ones        |
| `frame[29]`           | Proximity: MEDIUM     |                                                     |
| `frame[31]`           | Proximity: NEAR       |                                                     |
| `frame[33]`           | Proximity: TOO CLOSE  |                                                     |

## Software

The example PlatformIO program targets ATmega328P microcontroller. It reads frames from the controller and sends them through serial connection along with parsed sensor data.

> [!NOTE]  
> The parking sensors are not very stable and that is not caused by poor transmission sampling but rather by the controller itself. It can be observed when using the original display/buzzer.

## See also
[CarSensor by ericwinck](https://github.com/ericwinck/CarSensor/) - an approach to interface with similiar yet different parking sensor controller