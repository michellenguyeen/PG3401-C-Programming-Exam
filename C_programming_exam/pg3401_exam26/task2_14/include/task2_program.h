/*----------------------------------------------------------------------

PROSJEKT:		PG3401 EKSAMEN - VAAR 2026 - OPPGAVE 2
KANDIDATNR.:	14
BESKRIVELSE:	HEADERFIL FOR TASK2_PROGRAM.C
					KONSTANTER OG FUNKSJONSDEKLARASJONER

----------------------------------------------------------------------*/

#ifndef TASK2_PROGRAM_H
#define TASK2_PROGRAM_H

/*** Funksjonsdeklarasjoner for .c-filer *************************/
int isAbundantNumber (int n);
int isCubeNumber (int n);
int isDeficientNumber (int n);
int isFibonacci (int n);
int isSquareNumber (int n);
int isOdd (int n);
int isPerfectNumber (int n);
int isPrime (int n);

/*** Struct for lagring av metadata ******************************/
struct TASK2_NUMBERS_METADATA {
	int iIndex;
	int iNumber;
	int bIsFibonacci;
	int bIsPrimeNumber;
	int bIsSquareNumber;
	int bIsCubeNumber;
	int bIsPerfectNumber;
	int bIsAbundantNumber;
	int bIsDeficientNumber;
	int bIsOddNumber;
};

#endif

/*** SLUTT PAA FIL - task2_program.h ****************************/
