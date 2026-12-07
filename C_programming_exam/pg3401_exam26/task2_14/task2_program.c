/*-----------------------------------------------------------

PROSJEKT:		PG3401 EKSAMEN - VAAR 2026 - OPPGAVE 2
KANDIDATNR.:	14
BESKRIVELSE:	HOVEDPROGRAM FOR OPPGAVE 2
					LESER TALL FRA INPUTFIL, KLASSIFISERER DEM MED
					FUNKSJONER FRA FERDIGLAGDE .C-FILER OG PRINTER
					RESULTATER I BINARY TIL OUTPUTFIL

-----------------------------------------------------------*/

/*** Standard C-biblioteker ********************************/
#include <stdio.h>
#include <string.h>

/*** Header-fil til oppgave ********************************/
#include "task2_program.h"

/***********************************************************/
/*** HOVEDFUNKSJON *****************************************/
/***********************************************************/
int main() {

/*** Variabeldeklarasjoner *********************************/
	FILE *pInputFile = NULL;
	FILE *pOutputFile = NULL;
	struct TASK2_NUMBERS_METADATA stMetadata;
	int iNumber = 0;
	int iIndex = 0;
	int iTotalSum = 0;
	
	/* Aapne inputfil for lesing med sjekk om alt gikk bra */
	pInputFile = fopen("pgexam26_test.txt", "r");
	if (pInputFile == NULL) {
		puts("ERROR: Kunne ikke aapne inputfilen.");
		return 1;
	} else {
		puts("- Aapner filen pgexam26_test.txt for lesing");
	}
	
	/* Aapne outputfil for binary skriving med sjekk om alt gikk bra */
	pOutputFile = fopen("pgexam26_output.bin", "wb");
	if (pOutputFile == NULL) {
		puts("ERROR: Kunne ikke aapne outputfilen.");
		fclose(pInputFile);
		return 1;
	} else {
		printf("- Aapner filen pgexam26_output.bin for lagring\n\n");
		printf("~ ~ ~ Starter analyse av tall ~ ~ ~\n\n");
	}
	
	/* Les tall og valider om tallet er positivt */
	while (fscanf(pInputFile, "%d", &iNumber) == 1) {
		if (iNumber < 0) {
			printf("OPS! Nummer %d er negativt.\n", iNumber);
			continue;
		}
		
		/* God praksis - memset*/
		/* Nullstille struct selv om verdier settes manuelt - unngaa soppelverdier i minnet senere */
		memset(&stMetadata, 0, sizeof(struct TASK2_NUMBERS_METADATA));
		
		/* Putt inn verdier */
		stMetadata.iIndex = iIndex++;
		stMetadata.iNumber = iNumber;
		stMetadata.bIsFibonacci = isFibonacci(iNumber);
		stMetadata.bIsPrimeNumber = isPrime(iNumber);
		stMetadata.bIsSquareNumber = isSquareNumber(iNumber);
		stMetadata.bIsCubeNumber = isCubeNumber(iNumber);
		stMetadata.bIsPerfectNumber = isPerfectNumber(iNumber);
		stMetadata.bIsAbundantNumber = isAbundantNumber(iNumber);
		stMetadata.bIsDeficientNumber = isDeficientNumber(iNumber);
		stMetadata.bIsOddNumber = isOdd(iNumber);
		
		/* Skriv binary til outputfil og sjekk om alt gikk bra */
		if (fwrite(&stMetadata, sizeof(struct TASK2_NUMBERS_METADATA), 1, pOutputFile) != 1) {
			puts("ERROR: Kunne ikke aapne outputfilen.");
			fclose(pInputFile);
			fclose(pOutputFile);
			return 1;
		}
		printf("- Tall nr %d med verdi: %d\n\n", stMetadata.iIndex, stMetadata.iNumber);
		iTotalSum++;
	}
	
	printf("- %d tall ble skrevet til pgexam26_output.bin\n", iTotalSum);
	
	/* Vise antall bytes totalt */
	printf("- Totalt %lu bytes ble skrevet binary til pgexam26_output.bin\n",
	(unsigned long)(iTotalSum * sizeof(struct TASK2_NUMBERS_METADATA)));

	
	/* Lukk begge filer med sjekk om alt gikk bra */
	if (fclose(pInputFile) == 0) {
		puts("- Inputfil ble lukket");
	} else {
		puts("ERROR: Kunne ikke lukke inputfilen");
	}
	
	if (fclose(pOutputFile) == 0) {
		puts("- Outputfil ble lukket");
	} else {
		puts("ERROR: Kunne ikke lukke outputfilen");
	}
	
	printf("\n~ ~ ~ Programmet er ferdig! ~ ~ ~\n");
	
	return 0;
}

/*** SLUTT PAA FIL - task2_program.c ******************************/
