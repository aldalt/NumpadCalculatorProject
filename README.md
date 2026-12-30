# NumpadCalculatorProject
A numberpad for a computer with a built in scientific calculator, that can push answers to the computer over USB.

## Overview
Making quick scientific calculations is an essential part of any engineer's job. Existing standalone calculators, such as the TI-84 Plus CE, work great for this purpose, but they require the user to enter in the result manaully to the computer. All major operating systems also include built-in calculators, but the layouts can still be counterintuitive, and you still need to copy and paste the answer directly into wherever you are working. All of these calcuators have one major flaw: They require some degree of manual entry of the answer into the field, whether this is by typing the answer in manually from a standalone calculator, or by copy and pasting the result in from the Windows calculator. The reason that this is a problem is because anywhere where there is manual entry involved in entering an answer, there is always room for typing mistakes or missing a character when highlighting an answer. Not to mention you need to either pull out a standalone calculator or open the app in Windows whenever you need to make a calculation.

To address this issue, I decided to design my own standalone numberpad with a calculator built in. Since I have a small desk, I have been using a 60 percent keyboard, which omits the numberpad and function keys to save desk space. This proved to be yet another reason why a standalone number pad is helpful for me.

The idea was to create a calculator such that when I hit enter to get my answer, I can just hit a send button to instantly send the answer to the computer, without having to copy and paste or enter anything manually into the computer. However, when I don't need a calculator and just need to enter some numbers, I can just put the device in numpad mode and enter numbers into the computer like a standard keyboard number pad. Whenever I need to make a calculation or do some quick number entry, the device is right there on my desk, and I can just do the calculations as necessary and hit the send button to instantly populate whatever field I need to on my computer.

Whilst doing research for this project, it occured to me that there is currently no commercially available calculator on the market that has all of these features: The ability to do scientific calculations, send the result directly to the computer, allow for the use of function keys, and function as a numberpad when not being used in calculator mode. There are cheap numberpad kits that you can get on AliExpress or Amazon to make your own mechanical numberpad, but they generally lack some or all of these features. Not to mention, the layouts can be cramped and unideal.

To build a device to solve these problems and suit my needs, I decided to design an embedded device with an STM32 microcontroller, a custom PCB, a display, and a full mechanical keyboard numberpad.

## Features
This device has numerous features that set it apart from commercially available number pads and calculators:

### Dual Modes
This device has two modes of operation: Numberpad mode and calculator mode. When in numberpad mode, the device acts like any other numberpad, allowing the user to quickly enter numbers into the computer just like a regular keyboard. It also retains the standard num lock functionality, such that the secondary numberpad functions can be used when num lock is turned off. When in calculator mode, the device allows for calculations to be made on the device without sending each keystroke to the computer. Each keypress adds the number or operator to an input string, which the device then parses and evaluates and displays on the screen.

### Automatic Answer Population
Perhaps the most unique feature of this calculator is the automatic answer population on the computer. When using the device in calculator mode, you can enter your expression as you wish and hit enter to get the evaluated answer, but if you wish to populate a field on the comptuer with the answer, you can simply hit the Send to Computer button to automatically send the answer to the computer, without having to enter it manually. 

### Function keys
In additon to the standard numberpad keys, the device also features 12 function keys to the right of the numperpad block. When in numpad mode, these simply act as the F1-F12 keys on the keyboard, sending the keypresses directly to the computer. When in calculator mode, these buttons are assigned to the different scientific operators, such as trigonometry, exponents, square roots, parentheses, etc.

## Demonstration
[Add Video Here]

## Hardware

|COMPONENT|MODEL|PURPOSE|
|:----|:----|:----|
|Microcontroller|STM32 F411 "Blackpill"|Control the device and run custom firmware|
|Display|Adafruit 2.42" Monochrome OLED|Display calculator input and output|
|PCB|Custom PCBWay PCB|Connect all of the hardware together and be a backbone for the electronics|
|Key Switches|Cherry MX Silent Black|Register key presses|
|Numpad Keycaps|EPBT Dye-Sub PBT Keycaps|Show numberpad legends|
|Function Keycaps|Adafruit Relegendable Keycaps|Show function legends|
|Diodes|1N4148|Allow for anti-ghosting and N-Key rollover|
|Hot Swap Sockets|Kailh MX Hot Swap Sockets|Allow for easy switch replacement without soldering|
|Stabilizers|NovelKeys Screw-in PCB Mount|Stabilize long keys|

### Custom PCB
The defining aspect of the hardware for this device is the custom made PCB. While numberpad PCBs are available cheaply on the internet, no commercially available options existed that would work with all of the features that I sought to add. Because of this, I decided that creating my own PCB and my own firmware would be the way to go here. Before designing my PCB, I created a prototype on a breadboard to ensure that all of the hardware would function together.

I decided to use an STM32 "Blackpill" board as the brain for this project. They are widely available and well documented on the internet, making it a great option for prototyping and small embedded devices. This was perhaps the greatest compromise that I had to make on this project. The ideal way to go would have been to solder a bare STM32 chip directly to the custom PCB, with all of the necessary smaller components around it. However, I was working on this project away from campus at my parents' house, where I did not have the proper tools at my disposal to allow me to solder such components to a PCB. All I had was a basic soldering iron, which allowed me to solder the Blackpill board onto the PCB. While the dedicated Blackpill board serves as the brain for the project, the PCB allows all of the switches and the display to be connected in the proper layout and orientaiton, and allow for clean looking electronics that would fit well in an enclosure.

On the PCB, I decided to add Kailh hot swap sockets, to ensure that the Cherry MX mechanical switches that I decided to use could be swapped out for a different switch any time without having to desolder the device. These were simply soldered onto the back of the PCB, and allow for easy switch replacement in the future without having to desolder. Furthermore, additional holes were added for stabilizers for the long keys to ensure stable operation. Each switch also has its own diode, to prevent ghosting and give the device N-Key Rollover. 

[Add a picture of the hot swap socket]

The PCB was designed in KiCad, a simple, free schematic and PCB design software that I had some experience using from ECE 27000. I first created a schematic for the entire device, which could then be easily converted to a PCB layout within the software, after choosing footprints for each component. External libraries were utilized for footprints for the STM32 Blackpill board and the Kailh Hot Swap Sockets. The layout of the PCB features a standard key matrix layout, allowing for simple connectivity and operation. All of this was easily accomplished in two layers. The PCB was manufactured by a company called PCBWay in China.

[Add a screenshot of the KiCad PCB Design]

[Add a picture of the PCB]

### Schematic

[Add a screenshot of the schematic]

### Pinout

[Add a table for the pinout]

### Keyboard Layout

For the layout of the numberpad calculator, I wanted to ensure that it was simple and intuitive. Thus, I decided to keep the standard numberpad layout on the left side, while adding the 12 function keys to the right. A backspace button was placed above the function keys, and the mode button was placed above the function keys with a blank space between it and the backspace button so that it doesn't get pressed accidentally. This layout ensures simplicity of use and wide keycap compatibility. 

The 31 keys are wired together using a 5x6 key matrix for the numberpad and function keys, with the mode key getting its own dedicated GPIO pin. This was done for simplicity of design, such that 31 separate GPIO channels would not be needed. However, due to the akward placement of the switches in the middle of the long keys, the matrix was not perfectly evenly laid out on the PCB, and some traces had to be made awkward shapes to account for this. Nevertheless, the key matrix works simply and effectively. 

### Display

The device features a 2.42" monochrome OLED display for displaying calculator inputs and outputs. This screen was chosen because it is large enough to be easily readable from on a desk, but not so large as to make the device's footprint excessively large. It is wired to the STM32 using the SPI protocol, to ensure seamless and smooth transmission of data between them. 

## Software

### Real Time Operating System

### Key Matrix

### USB Transmission

## System Architecture

## 3D Printed Enclosure

## Future Improvements

## Author

Alexander Alt

Computer Engineering Student

Purdue University

West Lafayette, IN