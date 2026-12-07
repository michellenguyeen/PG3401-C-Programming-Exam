/*--------------------------------------------------------------------

PROSJEKT:		PG3401 EKSAMEN - VAAR 2026 - OPPGAVE 3
KANDIDATNR.:	14
BESKRIVELSE:	HJELPEFUNKSJONER FOR TRYGG HAANDTERING AV INPUT FRA
					BRUKER. INNEHOLDER FUNKSJONER FOR AA LESE TEKST OG TALL,
					FJERNE WHITESPACE FRA STRENGER OG TOMME STDINBUFFER

--------------------------------------------------------------------*/

/*** Standard C-biblioteker *****************************************/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/*** Headerfil ******************************************************/
#include "utility.h"
#include "examprog.h"

/*** For bedre lesbarhet ********************************************/
#define TRUE 1
#define FALSE 0

/********************************************************************/
/*** FUNKSJONER *****************************************************/
/********************************************************************/

/*** Fjern whitespace paa strenger fra brukerinput ******************/
void RmWhiteSpace (char *pszText) {

	/* Variabeldeklarering etter C89-standard */
	int iStart = 0;
	int iEnd;
	int i;
	
	/* Sjekk hvis streng er tom */
	/* NULL-sjekk for strlen for aa unngaa programkraesj */
	if (pszText == NULL || pszText[0] == '\0') {
		return;
	}
	iEnd = strlen(pszText) - 1; /* Finn siste tegn i streng */
	
	/* Finn forste tegn som ikke er whitespace */
	while (pszText[iStart] == ' ' || pszText[iStart] == '\n' ||
			pszText[iStart] == '\r' || pszText[iStart] == '\t') {
		iStart++;		
	}
	
	/* Flytt tekst fram hvis whitespace finnes i starten */
	if (iStart > 0) {
		i = 0;
		
		while (pszText[iStart] != '\0') {
			pszText[i] = pszText[iStart];
			iStart++;
			i++;
		}
		pszText[i] = '\0';
	}
	
	/* Fjern whitespace paa slutten - erstatt med '\0' */
	while (iEnd >= 0 && (pszText[iEnd] == ' ' || pszText[iEnd] == '\n'
								|| pszText[iEnd] == '\r' || pszText[iEnd] == '\t')) {
		pszText[iEnd] = '\0';
		iEnd--;
	}
}

/*** Sorge for trygg lesing av streng fra brukerinput ***************/
void GetStringInput (char *pszBuffer, int iMaxLength) {

	/* Variabeldeklarering */
	int i = 0;
	int c = 0;
	
	/* Sjekk om parametere er gyldige */
	if (pszBuffer == NULL || iMaxLength <= 0) {
		return;
	}
	
	/* Les fra stdin til linjeskift eller slutt paa brukerinput */
	while (i < iMaxLength - 1) {
		c = getchar();
		if (c == '\n' || c == EOF) {
			break;
		}
		pszBuffer[i] = (char) c;
		i++;
	}
	
	/* Avslutt streng med null-terminating */
	pszBuffer[i] = '\0';
	
	/* Hvis brukerinput er mer enn buffer - tom stdin */
	if (c != '\n' && c != EOF) {
		ClearStdin();
	}
	
	/* Fjern whitespace fra start og slutt av input */
	RmWhiteSpace(pszBuffer);
}

/*** Sorge for trygg lesing av tall fra brukerinput ***************/
int GetIntegerInput (const char *pszPrompt, int *piBuffer) {
	char szBuffer[MAX_INPUT_LEN];
	
	/* Sjekk om paramtere er gyldigee */
	if (pszPrompt == NULL || piBuffer == NULL) {
		return FALSE;
	}
	
	/* While loop til gyldig input fra bruker */
	/* "%s" for aa ungaa format string vulnerability */
	while (TRUE) {
		printf("%s", pszPrompt);
		
		/* Sjekk om input ble lest riktig */
		if (fgets(szBuffer, sizeof(szBuffer), stdin) == NULL) {
			printf("Kunne ikke lese input. Vennligst prov igjen.\n");
			continue;
		}
		
		/* Sjekk om input er for lang eller tom resten av stdin - fjern linjeskift */
		if (strchr(szBuffer, '\n') == NULL ) {
			ClearStdin();
		} else {
			szBuffer[strcspn(szBuffer, "\n")] = '\0';
		}
		
		/* Prov aa konvertere til integer */
		if (sscanf(szBuffer, "%d", piBuffer) == 1) {
			return TRUE;
		} else {
			printf("Ikke et gyldig tall. Vennligst prov igjen.\n");
		}
	}
}

/*** Tomme stdin slik at det er klart for ny input ****************/
void ClearStdin (void) {
	int c;
	
	/* Les og fjern tegn til linjeskift eller slutt paa input */
	while ((c = getchar()) != '\n' && c != EOF);
}

/*** SLUTT PAA FIL - utility.c ************************************/
