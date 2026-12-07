/*----------------------------------------------------------------------

PROSJEKT:		PG3401 EKSAMEN - VAAR 2026 - OPPGAVE 3
KANDIDATNR.:	14
BESKRIVELSE:	FUNKSJONSDEKLARASJONER FOR TRYGG HAANDTERING AV INPUT
					FRA BRUKER OG HJELPEFUNKSJON FOR FJERNING AV WHITESPACE
					FRA STRENGER FOR BRUKERVENNLIGHET OG ROBUSTHET

----------------------------------------------------------------------*/

#ifndef UTILITY_H
#define UTILITY_H

/*** Konstanter *******************************************************/
#define MAX_INPUT_LEN 300 /* Maks lengde for inputbuffer (max_justification paa 256 + litt margin) */

/*** Funksjonsdeklarasjoner *******************************************/
void RmWhiteSpace (char *pszText);
void GetStringInput (char *pszBuffer, int iMaxLength);
int GetIntegerInput (const char *pszPrompt, int *piBuffer);
void ClearStdin (void);

#endif

/*** SLUTT PAA FIL - utility.h ****************************************/
