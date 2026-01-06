/*
Compile:
	cl ppfs.c

Print file:
	copy file \\ComputerName\PrinterName

View printer queue:
	rundll32.exe printui.dll, PrintUIEntry /o /n "PrinterName"

Circuit diagram:
	PC			ATARI
	2 (D0)		12 (Paper Out)
	11 (Busy)	2 (D0)
	GND			GND
*/


#define _CRT_SECURE_NO_WARNINGS

#define PRINTER "USBLPT"

#include <windows.h>
#include <stdio.h>



int main(int argc, char* argv[])
{
	FILE *fr, *fw;
	char printer[MAX_PATH] = "\\\\", *fileName;
	DWORD len = MAX_PATH - 2;
	int err = 0;

	printf("Parallel Port File Sender v1.0\n(c) 2023 Stanislav Safronov\n\n");

	if (argc < 2)
	{
		printf("Usage:\n	ppfs.exe file\n\n");
		return 1;
	}

	GetComputerNameA(printer + 2, &len);
	strcat(printer, "\\");
	strcat(printer, PRINTER);

	fileName = argv[1];
	printf("Loading file '%s'... ", fileName);

	fr = fopen(fileName, "rb");
	if (fr)
	{
		printf("Opening printer '%s'... ", printer);

		fw = fopen(printer, "wb");
		if (fw)
		{
			int ch, n;

			printf("Sending... ");

			fputs("10101010", fw);

			while ((ch = fgetc(fr)) != EOF)
			{
				fputs("00101011", fw);

				for (n = 0; n < 8; n++)
				{
					fputc((ch & 0x80) ? '1' : '0', fw);
					ch <<= 1;
				}
			}

			fputs("00010111", fw);

			fclose(fw);

			printf("Done!\n");
		}
		else
		{
			printf("Error!\n");
			err = 2;
		}

		fclose(fr);
	}
	else
	{
		printf("Error!\n");
		err = 1;
	}

	if (!err)
	{
		strcpy(printer, "start rundll32.exe printui.dll, PrintUIEntry /o /n \"");
		strcat(printer, PRINTER);
		strcat(printer, "\"");
		system(printer);
	}

	return err;
}
