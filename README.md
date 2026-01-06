# Transferring Data to Atari Portfolio via USB-LPT

A few years ago, I purchased an Atari Portfolio — one of the world's first pocket-sized IBM PC-compatible computers from the late 1980s. The device was fully working, but a practical question soon came up: how do you load new programs or files onto it? The set included the Portfolio itself, a 32 KB memory card, and a parallel port (LPT) interface. The Portfolio has no USB, no Bluetooth — you can't just copy a file from a modern PC like we do today.

Fortunately, over the years enthusiasts have collected almost all the necessary software, including programs for exchanging data through the LPT port. The logical next step was to buy a USB-LPT adapter to connect the Portfolio to a PC. However, it quickly became clear that most available USB-LPT adapters are designed only for printers and do not support full two-way data exchange (EPP/ECP mode).

![Atari Portfolio, parallel port interface, and USB-LPT adapter](img/img1.jpg)

Then an idea came up: if the adapter can only "print," we can organize one-way data transfer by emulating a printer on the Portfolio side. On a Windows PC, data is simply "printed" to a virtual USB-LPT printer, and the Portfolio receives it as a character stream. This is a classic example of an **engineering workaround** — using an interface not for its intended purpose to achieve a goal. One important detail is that the USB-LPT adapter is used here strictly in "host > printer" mode, without direct access to LPT registers as was the case with classic ISA or PCI ports.

## Minimal hardware connection

After studying how the adapter works, it turned out that only three signals are needed:

- DATA (D0) — to send a data bit from the PC to the Portfolio.
- BUSY — a signal that the Portfolio uses to control the data flow.
- GND — common ground.

Connection diagram, pin numbers are given for standard DB-25:
| PC (LPT)    | Direction | Portfolio (LPT) |
|-------------|-----------|-----------------|
| 2 (D0)      | →         | 12 (Paper Out)  |
| 11 (BUSY)   | ←         | 2 (D0)          |
| 18-25 (GND) | ↔         | 18-25 (GND)     |

**Note:** Since the LPT port on the Portfolio is one-way, only control signal lines can be used for receiving data. The Portfolio controls the BUSY line, signaling the PC when it can send the next bit, while it receives the bit itself through the Paper Out line. Paper Out was chosen because on the Atari Portfolio side it can be read by software and used as a data input. This minimal setup works even with the simplest USB-LPT adapters that do not support two-way mode.

## Initial program loading

The most challenging part was the initial loading. To use this method, the receiver program (Parallel Port File Receiver) must already be running on the Portfolio. But how do you get it there if there's only DOS and built-in software?

An [article on Vintage Palmtops](https://palmtop.cosi.com.pl/2014/03/15/dhs-hacks-for-the-portfolio/) helped here, which describes in detail how to transfer files to the Portfolio even with no external interfaces at all. The key limitation — the receiver program must be as compact as possible, so it had to be written in assembly.

To prepare the `b16cat.com` program on the device, follow the instructions in the `b16cat.txt` file.

## Data transfer format

The receiver program on the Portfolio operates according to a strict bit-by-bit serial protocol:

1. Control byte `2Bh` (`00101011`) — signals the start of a new data byte and resets the internal bit counter.
2. Sequence of 8 data bits — transmitted via the DATA line. After receiving each bit, the Portfolio sets the BUSY signal to confirm readiness for the next one.
3. Output of the received byte — done via DOS interrupt (int 21h, AH=02h), i.e., immediately to the screen or to a file.
4. End byte `17h` (`00010111`) — signals the end of transmission.

Thus, the stream looks like this: `[2Bh] > [data byte] > ... > [2Bh] > [data byte] > [17h]`. All synchronization is handled through the BUSY signal.

## Implementation notes

The code is written as simply as possible — first and foremost for clarity and easy reproduction. Bit-by-bit transfer via BUSY is, of course, very slow — on the order of a few kilobits per second. However, for loading small utilities, text files, or configurations, this is quite sufficient.

To significantly speed up the transfer, you could: send 2–4 bits in parallel, add an output buffer on the Portfolio, and remove the sync byte.

**The most important point in Windows setup**: in the printer driver you must select **Generic / Text Only**, and the **Share this printer** option must be enabled, with the printer name set to **USBLPT**. This is critical so that the OS does not try to interpret the data as graphics or formatted text, but sends it "as is." The Portfolio expects a raw byte stream.

![Ports properties](img/img2.jpg)

![Sharing properties](img/img3.jpg)

For sending data, a PC program was written that forms a binary stream exactly according to the described protocol and sends it to the virtual printer USBLPT.

Thus, to transfer a file from a Windows PC to an Atari Portfolio you need:

1. Preparation on the Atari Portfolio:
- Prepare `b16cat.com` on the Portfolio by following the instructions in `b16cat.txt`
- In the built-in text editor, create a file `ppfr.hex` and copy into it the contents from the file of the same name
- Run `b16cat.com` to create `ppfr.com`:\
`b16cat.com < ppfr.hex > ppfr.com`
- Start the receiver by running the command:\
`ppfr.com > file.txt`

2. On the Windows PC command line, execute:\
`ppfs.exe file.txt`

All necessary files — including source code, compiled programs for both Portfolio and Windows, and instructions — are available in the project repository.

## Limitations of the method

This approach, while working, has several natural limitations stemming from its workaround nature:

1. **One-way transfer**. Data can only be sent from the PC to the Portfolio. For the reverse direction, a full two-way adapter and a different program would be needed.
2. **Low speed**. Bit-by-bit exchange via the BUSY control line is a compromise that ensures compatibility with the simplest adapters.
3. **Dependency on driver and OS**. The method relies on printer emulation in Windows. Correct transmission depends on the choice of a "raw" driver and its settings, which may change in new OS versions or with different adapter models.

## Conclusion

The method turned out to be simple, reliable, and quite sufficient for basic data-transfer tasks to the Atari Portfolio. It clearly demonstrates how even a limited interface can be made to work with minimal hardware and a clear software protocol.

Although it could always be optimized and sped up, the current implementation already covers most practical needs, making the use of this legendary pocket computer a little more convenient in the modern world. This approach does not claim to be universal, but it solves its task perfectly, turning the printer-only USB-LPT interface into a simple yet reliable data channel.
