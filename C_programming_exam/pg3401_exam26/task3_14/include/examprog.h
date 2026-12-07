/*--------------------------------------------------------------------

PROSJEKT:		PG3401 EKSAMEN - VAAR 2026 - OPPGAVE 3
KANDIDATNR.:	14
BESKRIVELSE:	HEADERFIL TIL EXAMPROG.C

--------------------------------------------------------------------*/

#ifndef EXAMPROG_H
#define EXAMPROG_H

/*** Konstanter ***************************************************************/
#define MAX_CANDIDATE_ID 10 	/* Maks lengde for kandidat-ID */
#define MAX_FILENAME 100		/* Maks lengde for filnavn */
#define MAX_JUSTIFICATION 256	/* Maks lengde for begrunnelsetekst */
#define MAX_TASKS 6 				/* Antall oppgaver paa eksamen */

/* For bedre lesbarhet */
#define TRUE 1
#define FALSE 0

/*** Double linked list struct for kandidater *********************************/
typedef struct _CANDIDATE {
	struct _CANDIDATE *pPrev;
	struct _CANDIDATE *pNext;
	
	char szCandidateID[MAX_CANDIDATE_ID];						/* Tekststreng for kandidat-id */
	char aszJustification[MAX_TASKS][MAX_JUSTIFICATION];	/* Begrunnelse paa hver oppgave */
	int aiPoints[MAX_TASKS];										/* Poeng for hver oppgave 0-100 */
	int abIsGraded[MAX_TASKS];										/* 1 hvis oppgave er vurdert - 0 hvis oppgave ikke er vurdert */
	float fScore;														/* Total score */	
} CANODE;

/*** Struct for head node - peker til forste og siste node ********************/
typedef struct _NODEHEAD {
	CANODE *pHead; /* Peker til forste node */
	CANODE *pTail; /* Peker til siste node */
} NODEHEAD;

/*** Funksjonsdeklarasjoner ***************************************************/
void InitNodeHead (NODEHEAD *pNodeHead);
int AddCandidate (NODEHEAD *pNodeHead, const char *pszCandidateID);
int AddCandidatesFromFile (NODEHEAD *pNodeHead, const char *pszFileName);
int SetGrade (NODEHEAD *pNodeHead, const char *pszCandidateID, int iTaskNum,
					int iPoints, const char *pszJustification);
char CalcGrade (float fScore);
float CalcTotalScore (CANODE *pCandidate);
void PrintAllCandidates (NODEHEAD *pNodeHead);
void PrintCandidatesByGrade (NODEHEAD *pNodeHead, char cGrade);
void PrintUngradedCandidates (NODEHEAD *pNodeHead);
void PrintOneCandidate (NODEHEAD *pNodeHead, const char *pszCandidateID);
void FreeList (NODEHEAD *pNodeHead);

#endif

/*** SLUTT PAA FIL - examprog.h ***********************************************/
