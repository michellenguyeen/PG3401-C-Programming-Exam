/*--------------------------------------------------------------------

PROSJEKT:		PG3401 EKSAMEN - VAAR 2026 - OPPGAVE 3
KANDIDATNR.:	14
BESKRIVELSE:	FUNKSJONER FOR AA HAANDTERE DOUBLE LINKED LIST
					MED EKSAMENSKANDIDATER - KALLES FRA MENU.C

--------------------------------------------------------------------*/

/*** Standard C-biblioteker *****************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*** Headerfil ******************************************************/
#include "examprog.h"

/*** For bedre lesbarhet ********************************************/
#define TRUE 1
#define FALSE 0

/*** Statiske hjelpefunksjoner - internt i denne filen **************/
static CANODE *CreateCandidate (const char *pszCandidateID);
static CANODE *FindCandidate (NODEHEAD *pNodeHead, const char *pszCandidateID);

/********************************************************************/
/*** LISTEFUNKSJONER ************************************************/
/********************************************************************/

/*** Sett pHead og pTail til NULL slik at liste starter tomt ********/
void InitNodeHead (NODEHEAD *pNodeHead) {
	
	if (pNodeHead != NULL) {
		pNodeHead -> pHead = NULL;
		pNodeHead -> pTail = NULL;
	}
}

/*** Allokerer minne for ny kandidat - initialiser feltene **********/
static CANODE *CreateCandidate (const char *pszCandidateID) {
	CANODE *pNew;
	
	/* Allokerer minne for ny node */
	pNew = (CANODE *) malloc(sizeof(CANODE));
	if (pNew == NULL) {
		return NULL;
	}
	
	/* Nullstill struct - unngaa soppelverdier */
	memset(pNew, 0, sizeof(CANODE));
	
	/* Kopier kandidat-ID inn i struct og sikre null-terminating */
	strncpy(pNew -> szCandidateID, pszCandidateID, MAX_CANDIDATE_ID - 1);
	pNew -> szCandidateID[MAX_CANDIDATE_ID - 1] = '\0';
	
	return pNew;
}

/*** Legg til ny kandidat sist i liste ******************************/
int AddCandidate (NODEHEAD *pNodeHead, const char *pszCandidateID) {
	CANODE *pNew;
	
	/* Sjekk at parametere er gyldige */
	if (pNodeHead == NULL || pszCandidateID == NULL) {
		return FALSE;
	}
	
	/* Opprett ny kandidat */
	pNew = CreateCandidate(pszCandidateID);
	if(pNew == NULL) {
		return FALSE;
	}
	
	/* Sett ny kandidat som head og tail hvis liste er tom */
	if (pNodeHead -> pHead == NULL) {
		pNodeHead -> pHead = pNew;
		pNodeHead -> pTail = pNew;
	} else {
	
		/* ellers legg kandidat sist i liste */
		pNew -> pPrev = pNodeHead -> pTail;
		pNodeHead -> pTail -> pNext = pNew;
		pNodeHead -> pTail = pNew;
	}
	return TRUE;
}

/*** Finn kandidat i liste basert paa kandidat-ID ********************/
static CANODE *FindCandidate (NODEHEAD *pNodeHead, const char *pszCandidateID) {
	CANODE *pThis;
	
	if (pNodeHead == NULL || pszCandidateID == NULL) {
		return NULL;
	}
	
	/* Start fra forste kandidat i liste */
	pThis = pNodeHead -> pHead;
	
	while (pThis != NULL) {
		if (strcmp(pThis -> szCandidateID, pszCandidateID) == 0) {
			return pThis;
		}
		pThis = pThis -> pNext;
	}
	
	/* Returner NULL hvis kandidat ikke ble funnet */
	return NULL;
}

/*** Frigjor alt minne og sett pekere til NULL **********************/
void FreeList (NODEHEAD *pNodeHead) {
	CANODE *pThis;
	CANODE *pNext;
	
	/* Sjekk at list head er gyldig */
	if (pNodeHead == NULL) {
		return;
	}
	
	/* Start fra forste kandidat i liste */
	pThis = pNodeHead -> pHead;
	
	/* Loop gjennom liste og frigjor minne for hver kandidat */
	while (pThis != NULL) {
		pNext = pThis -> pNext;
		free(pThis);
		pThis = pNext;
	}
	
	/* Sett pekere til NULL etter frigjoring - unngaa dangling pointers */
	pNodeHead -> pHead = NULL;
	pNodeHead -> pTail = NULL;
}

/**********************************************************************/
/*** VURDERING OG SCORE ***********************************************/
/**********************************************************************/

/*** Beregn total score basert paa vekting av oppgaver ****************/
float CalcTotalScore (CANODE *pCandidate) {
	float fTotal = 0.0f;
	
	/* Sjekk at kandidat er gyldig */
	if (pCandidate == NULL) {
		return 0.0f;
	}
	
	/* Vekt hver oppgave iht prosentene gitt i oppgavetekst */
	/* Task 1: 5% - Task 2: 15% - Task 3-6: 20% */
	fTotal += pCandidate -> aiPoints[0] * 0.05f;
	fTotal += pCandidate -> aiPoints[1] * 0.15f;
	fTotal += pCandidate -> aiPoints[2] * 0.20f;
	fTotal += pCandidate -> aiPoints[3] * 0.20f;
	fTotal += pCandidate -> aiPoints[4] * 0.20f;
	fTotal += pCandidate -> aiPoints[5] * 0.20f;
	
	return fTotal;
}

/*** Sett poeng og begrunnelse hos en kandidat ************************/
int SetGrade (NODEHEAD *pNodeHead, const char *pszCandidateID, int iTaskNum, 
					int iPoints, const char *pszJustification) {

	CANODE *pCandidate;
	
	/* Sjekk om parametere er gyldige */
	if (pNodeHead == NULL || pszCandidateID == NULL || pszJustification == NULL) {
		return FALSE;
	}
	
	/* Valider oppgavenummer (1-6 for brukervennlighet) */
	if (iTaskNum < 1 || iTaskNum > MAX_TASKS) {
		return FALSE;
	}
	
	/* Valider poengsum (0-100) */
	if (iPoints < 0 || iPoints > 100) {
		return FALSE;
	}
	
	/* Finn kandidat i liste */
	pCandidate = FindCandidate(pNodeHead, pszCandidateID);
	if (pCandidate == NULL) {
		return FALSE;
	}
	
	/* Sett poeng for spesifik oppgave - juster til 0-5 for array index */
	pCandidate -> aiPoints[iTaskNum - 1] = iPoints;
	
	/* Kopier begrunnelse inn i struct og sikre null-terminating */
	strncpy(pCandidate -> aszJustification[iTaskNum - 1], pszJustification, MAX_JUSTIFICATION - 1);
	pCandidate -> aszJustification[iTaskNum - 1][MAX_JUSTIFICATION - 1] = '\0';
	
	/* Marker oppgave som vurdert */
	pCandidate -> abIsGraded[iTaskNum - 1] = TRUE;
	
	/* Oppdater total score */
	pCandidate -> fScore = CalcTotalScore(pCandidate);
	return TRUE;
}

/*********************************************************************/
/*** KARAKTERER OG UTSKRIFT ******************************************/
/*********************************************************************/

/*** Beregn bokstavkarakter A-F basert paa totale score **************/
char CalcGrade (float fScore) {
	
	/* Karakterskala */
	if (fScore >= 90.0f) return 'A';
	if (fScore >= 80.0f) return 'B';
	if (fScore >= 60.0f) return 'C';
	if (fScore >= 50.0f) return 'D';
	if (fScore >= 40.0f) return 'E';
	return 'F';
}

/*** Skriv ut alle kandidater i liste med baade score og karakter *****/
void PrintAllCandidates (NODEHEAD *pNodeHead) {
	CANODE *pThis;
	int iCount = 0;
	int iAllGraded;
	int i;
	
	/* Sjekk om liste er gyldig */
	if (pNodeHead == NULL) {
		printf("ERROR: Listen er ikke initialisert.\n");
		return;
	}
	
	/* Sjekk om liste er tom */
	if (pNodeHead -> pHead == NULL) {
		printf("Ingen kandidater er registrert.\n");
		return;
	}
	
	/* Print ut tabell */
	printf("\n~ ~ ~ ALLE KANDIDATER ~ ~ ~\n");
	/* Venstrejustert streng (20 tegn, 15 tegn, 12 tegn) format for ryddighet og luft mellom kolonnene */
	printf("%-20s %-15s %-12s\n", "Kandidat-ID", "Score", "Karakter");
	printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
	
	pThis = pNodeHead -> pHead;
	
	while (pThis != NULL) {
		/* Sjekk om alle oppgaver er vurdert */
		iAllGraded = TRUE;
		for (i = 0; i < MAX_TASKS; i++) {
			if (pThis -> abIsGraded[i] == FALSE) {
				iAllGraded = FALSE;
				break;
			}
		}
		
		/* Hvis TRUE, print score og karakter, hvis ikke print "-" */
		if (iAllGraded == TRUE) {
				printf("%-20s %-15.2f %-12c\n", /* .2 paa 15.2f for aa vise 2 desimaler paa score */
					pThis -> szCandidateID,
					pThis -> fScore,
					CalcGrade(pThis -> fScore));
		} else {
			printf("%-20s %-15s %-12c\n",
				pThis -> szCandidateID,
				"-",
				'-');
		}
		pThis = pThis -> pNext;
		iCount++;
	}
	printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
	printf("Totalt antall kandidater: %d\n", iCount);
}

/*** Skriv ut alle kandidater med en spesifikk karakter ***************/
void PrintCandidatesByGrade (NODEHEAD *pNodeHead, char cGrade) {
	CANODE *pThis;
	int iCount = 0;
	int iAllGraded;
	int i;
	
	/* Sjekk om liste er gyldig */
	if (pNodeHead == NULL) {
		printf("ERROR: Listen er ikke initialisert.\n");
		return;
	}
	
	/* Sjekk om liste er tom */
	if (pNodeHead -> pHead == NULL) {
		printf("Ingen kandidater er registrert.\n");
		return;
	}
	
	/* Valider at karakter er gyldig */
	if (cGrade < 'A' || cGrade > 'F') {
		printf("ERROR: Karakteren er ugyldig. Vennligst bruk bokstavene A-F.\n");
		return;
	}
	
	/* Print ut tabell */
	printf("\n~ ~ ~ KANDIDATER MED KARAKTER %c ~ ~ ~\n", cGrade);
	printf("%-20s %-15s\n", "Kandidat-ID", "Score");
	printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
	
	/* Loop gjennom liste og print ut kandidater med matchende karakter */
	pThis = pNodeHead -> pHead; 
	
	while (pThis != NULL) {
		iAllGraded = TRUE;
		for (i = 0; i < MAX_TASKS; i++) {
			if (pThis -> abIsGraded[i] == FALSE) {
				iAllGraded = FALSE;
				break;
			}
		}
		
		if (iAllGraded == TRUE && CalcGrade (pThis -> fScore) == cGrade) {
			/* .2 paa 15.2f for aa vise kun 2 desimaler paa score */
			printf("%-20s %-15.2f\n", pThis -> szCandidateID, pThis -> fScore);
			iCount++;
		}
		pThis = pThis -> pNext;
	}
	printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
	printf("Antall kandidater med karakter %c: %d\n", cGrade, iCount);
}

/*** Print ut alle kandidater som ikke er vurdert *********************/
void PrintUngradedCandidates (NODEHEAD *pNodeHead) {
	CANODE *pThis;
	int i;
	int iAllGraded;
	int iCount = 0;
	
	/* Sjekk om liste er gyldig */
	if (pNodeHead == NULL) {
		printf("ERROR: Listen er ikke initialisert.\n");
		return;
	}
	
	/* Sjekk om liste er tom */
	if (pNodeHead -> pHead == NULL) {
		printf("Ingen kandidater er registrert.\n");
		return;
	}
	
	/* Print ut tabell */
	printf("\n~ ~ ~ KANDIDATER (IKKE FERDIG VURDERT) ~ ~ ~\n");
	printf("%-20s %-20s\n", "Kandidat-ID", "Gjenstaaende oppgaver aa rette");
	printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
	
	pThis = pNodeHead -> pHead;
	
	while (pThis != NULL) {
		/* Sjekk om alle oppgaver er vurdert */
		iAllGraded = TRUE;
		for (i = 0; i < MAX_TASKS; i++) {
			if (pThis -> abIsGraded[i] == FALSE) {
				iAllGraded = FALSE;
				break;
			}
		}
		
		/* Hvis ikke alle oppgaver er vurdert, print ut denne kandidaten */
		if (iAllGraded == FALSE) {
			printf("%-20s ", pThis -> szCandidateID);
		
			/* Print ut oppgaver som mangler vurdering */
			for (i = 0; i < MAX_TASKS; i++) {
				if (pThis -> abIsGraded[i] == FALSE) {
					printf("Task %d ", i + 1);
				}
			}
			printf("\n");
			iCount++;
		}
		pThis = pThis -> pNext;
	}
	printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
	printf("Antall kandidater som mangler vurdering: %d\n", iCount);
}

/*** Print ut detaljert informasjon om en kandidat **********************/
void PrintOneCandidate (NODEHEAD *pNodeHead, const char *pszCandidateID) {
	CANODE *pCandidate;
	int iAllGraded;
	int i;
	
	/* Sjekk om parametere er gyldige */
	if (pNodeHead == NULL || pszCandidateID == NULL) {
		printf("ERROR: Parametere er ikke gyldige.\n");
		return;    
	}
	
	/* Finn kandidaten i liste */
	pCandidate = FindCandidate(pNodeHead, pszCandidateID);
	if (pCandidate == NULL) {
		printf("Kandidat med ID '%s' ble ikke funnet.\n", pszCandidateID);
		return;
	}
	
	/* Sjekk om alle oppgaver er ferdig vurdert */
	iAllGraded = TRUE;
	for (i = 0; i < MAX_TASKS; i++) {
		if (pCandidate -> abIsGraded[i] == FALSE) {
			iAllGraded = FALSE;
			break;
		}
	}
	
	/* Print ut detaljert informasjon */
	printf("\n~ ~ ~ KANDIDAT %s ~ ~ ~\n", pCandidate -> szCandidateID);
	if (iAllGraded == TRUE) {
		printf("Total score: %.2f\n", pCandidate -> fScore);
		printf("Karakter: %c\n", CalcGrade(pCandidate -> fScore));
	} else {
		printf("Total score: -\n");
		printf("Karakter: -\n");	
	}
	printf("\n");
	
	/* Print ut poeng og begrunnelse for hver oppgave */
	for (i = 0; i < MAX_TASKS; i++) {
		printf("Task %d:\n", i + 1);
		
		if (pCandidate -> abIsGraded[i] == TRUE) {
			printf("Poeng: %d av 100\n", pCandidate -> aiPoints[i]);
			printf("Begrunnelse: %s\n", pCandidate -> aszJustification[i]);
		} else {
			printf("Ikke vurdert enda.\n");
		}
		printf("\n");
	}
}

/***********************************************************************/
/*** FILHAANDTERING ****************************************************/
/***********************************************************************/

int AddCandidatesFromFile (NODEHEAD *pNodeHead, const char *pszFileName) {
	FILE *pFile = NULL;
	
	/* Plass til ID, linjeskift og null */
	char szLine[MAX_CANDIDATE_ID + 2];
	int iCount = 0;
	
	/* Sjekk om parametere er gyldige*/
	if (pNodeHead == NULL || pszFileName == NULL) {
		return FALSE;
	}
	
	/* Aapne fil for lesing */
	pFile = fopen(pszFileName, "r");
	if (pFile == NULL) {
		printf("ERROR: Kunne ikke aapne filen '%s'.\n", pszFileName);
		return FALSE;
	}
	
	/* Les fil linje for linje med fgets - unngaa buffer overflow */
	while (fgets(szLine, sizeof(szLine), pFile) != NULL) {
	
		/* Fjern linjeskift paa slutten hvis finnes */
		szLine[strcspn(szLine, "\n")] = '\0';
		
		/* Hopp over tomme linjer - robusthet */
		if (strlen(szLine) == 0) {
			continue;
		}
		
		/* Legg kandidat i liste */
		if (AddCandidate(pNodeHead, szLine) == TRUE) {
			iCount++;
		} else {
			printf("Kunne ikke legge til kandidat '%s'.\n", szLine);
		}
	}
	/* Lukk fil og vis antall kandidater som ble lest */
	if (fclose(pFile) != 0) {
		printf("Kunne ikke lukke filen '%s'.\n", pszFileName);
	}
	
	printf("%d kandidater lest fra filen '%s'.\n", iCount, pszFileName);
	return TRUE;
}

/*** SLUTT PAA FIL - examprog.c ****************************************/
