/*--------------------------------------------------------------------

PROSJEKT:		PG3401 EKSAMEN - VAAR 2026 - OPPGAVE 3
KANDIDATNR.:	14
BESKRIVELSE:	HOVEDMENY - MENYBASERT GRENSESNITT
					BRUKEREN KAN ADMINISTRERE EKSAMENSKANDIDATER.
					KALLER PÅ FUNKSJONER FRA EXAMPROG.C OG HAANDTERER
					DOUBLY LINKED LIST MED KANDIDATER. BRUKE HJELPE-
					FUNKSJONER FRA UTILITY.C FOR TRYGG INPUT.

--------------------------------------------------------------------*/

/*** Standard C-biblioteker *****************************************/
#include <stdio.h>
#include <string.h>

/*** Headerfil ******************************************************/
#include "examprog.h"
#include "utility.h"

/*** For bedre lesbarhet ********************************************/
#define TRUE 1
#define FALSE 0

/*** Enum for menyvalg - bedre lesbarhet og lettere å vedlikeholde **/
typedef enum {
	CHOICE_ADD_CANDIDATE = 0,
	CHOICE_LOAD_FROM_FILE = 1,
	CHOICE_GRADE_TASK = 2,
	CHOICE_SHOW_ALL = 3,
	CHOICE_SHOW_BY_GRADE = 4,
	CHOICE_SHOW_UNGRADED = 5,
	CHOICE_VIEW_CANDIDATE = 6,
	CHOICE_EXIT_MENU = 7
} MENU_CHOICE;

/*** Statiske hjelpefunksjoner - internt i denne filen **************/
static void PrintMenu (void);
static void MenuAddCandidate (NODEHEAD *pNodeHead);
static void MenuAddFromFile (NODEHEAD *pNodeHead);
static void MenuSetGrade (NODEHEAD *pNodeHead);
static void MenuPrintByGrade (NODEHEAD *pNodeHead);
static void MenuPrintOneCandidate (NODEHEAD *pNodeHead);

/********************************************************************/
/*** HOVEDFUNKSJON **************************************************/
/********************************************************************/

int main (void) {

	/* Pekere til forste og siste kandidat */
	NODEHEAD nodeHead;
	int iChoice = 0;
	
	/* Initialiser liste med pHead og pTail til NULL */
	/* puts: print uten variabler */
	InitNodeHead(&nodeHead);
	puts("\n~ ~ ~ ~ ~ ~ ~ ~ VELKOMMEN! ~ ~ ~ ~ ~ ~ ~");
	puts("~ ~ ~ ~ VURDERINGSSYSTEM EKSAMEN ~ ~ ~ ~");
	puts("~ ~ ~ ~ ~ ~ ~ ~ ~ PG3401 ~ ~ ~ ~ ~ ~ ~ ~");
	
	/* Loop som kjorer minst en gang fram til bruker avslutter program */
	do {
		PrintMenu();
		
		/* Trygg lesing av menyvalg for bruker - hvis input feiler, gaa videre */
		if (GetIntegerInput("\nSKRIV INN DITT VALG (0-7): ", &iChoice) == FALSE) {
			continue;
		}
		
		/* For typesikker switch - cast til MENU_CHOICE */
		/* Hver case kaller riktig funksjon basert paa valg fra bruker */
		switch ((MENU_CHOICE) iChoice) {
			case CHOICE_ADD_CANDIDATE:
				MenuAddCandidate(&nodeHead);
				break;
			case CHOICE_LOAD_FROM_FILE:
				MenuAddFromFile(&nodeHead);
				break;
			case CHOICE_GRADE_TASK:
				MenuSetGrade(&nodeHead);
				break;
			case CHOICE_SHOW_ALL:
				PrintAllCandidates(&nodeHead); /* Kaller direkte pga. ingen input */
				break;
			case CHOICE_SHOW_BY_GRADE:
				MenuPrintByGrade(&nodeHead);
				break;
			case CHOICE_SHOW_UNGRADED:
				PrintUngradedCandidates(&nodeHead);
				break;
			case CHOICE_VIEW_CANDIDATE:
				MenuPrintOneCandidate(&nodeHead);
				break;
			case CHOICE_EXIT_MENU:
				break;
			/* Hvis bruker skriver inn ugyldig tall */
			default:
				puts("Du har tastet ugyldig valg. Velg et tall mellom 0 til 7");
				break;
		}
	}
	while (iChoice != CHOICE_EXIT_MENU);
	
	/* Frigjor minne for avslutning for aa ungaa minnelekkasjer! */
	FreeList(&nodeHead);
	
	puts("\n ~ ~ ~ Paa gjensyn! ~ ~ ~");
	return 0;
}

/********************************************************************/
/*** HJELPEFUNKSJONER - MENY ****************************************/
/********************************************************************/

/*** Print ut hovedmenyen *******************************************/
static void PrintMenu (void) {
	
	puts("\n*~*~*~*~*~ HVA VIL DU GJORE? ~*~*~*~*~*");
	puts("[0] Legg til kandidater manuelt");
	puts("[1] Legg til kandidater fra fil");
	puts("[2] Vurder en oppgave");
	puts("[3] Se alle kandidater med score og karakter");
	puts("[4] Se kandidater med en spesifikk karakter");
	puts("[5] Se kandidater som ikke er ferdig vurdert");
	puts("[6] Se detaljert informasjon om en kandidat");
	puts("[7] Avslutt program");
}

/*** Legg til kandidat manuelt **************************************/
static void MenuAddCandidate (NODEHEAD *pNodeHead) {
	/* Lokal variabel - max 10 tegn */
	char szCandidateID[MAX_CANDIDATE_ID];
	
	/* printf her for aa unngaa linjeskift der input skal vaere */
	printf("Skriv inn kandidaten sin ID: ");
	
	/* Hindre buffer overflow */
	GetStringInput(szCandidateID, MAX_CANDIDATE_ID);
	
	/* Validere input - sjekk om bruker har skrevet noe */
	if (strlen(szCandidateID) == 0) {
		puts("Ops! Vennligst skriv inn kandidat-ID.");
		return;
	}
	
	/* Alloker minne og legg til kandidat - returner TRUE hvis det gikk bra */
	if (AddCandidate(pNodeHead, szCandidateID) == TRUE) {
		printf("Kandidat '%s' er lagt til.\n", szCandidateID);
	} else {
		puts("Kunne ikke legge til kandidat. Prov igjen.");
	}
}


/*** Legg til kandidat fra fil **************************************/
static void MenuAddFromFile (NODEHEAD *pNodeHead) {

	/* Lagre filnavnet bruker skriver inn */
	char szFileName[MAX_FILENAME];
	
	printf("Skriv inn filnavn: ");
	
	/* Trygg lesing av filnavn fra utility.c */
	/* For aa ikke skrive utenfor buffer */
	GetStringInput(szFileName, MAX_FILENAME);
	
	/* Validere input - bruker maa skrive inn input */
	if (strlen(szFileName) == 0) {
		puts("Ops! Vennligst skriv inn gyldig filnavn.");
		return;
	}
	
	/* Kall funksjon fra examprog.c - lese linje for linje */
	/* LEgge hver kandidat-id til i liste*/
	AddCandidatesFromFile(pNodeHead, szFileName);
}

/*** Sett karakter paa en oppgave ************************************/
static void MenuSetGrade (NODEHEAD *pNodeHead) {
	/* Variabler - lagre input */
	char szCandidateID[MAX_CANDIDATE_ID];
	char szJustification[MAX_JUSTIFICATION];
	int iTaskNum = 0;
	int iPoints = 0;
	
	/* Lese kandidat-ID som skal vurderes */
	printf("Skriv inn kandidaten sin ID: ");
	GetStringInput(szCandidateID, MAX_CANDIDATE_ID);
	
	if (strlen(szCandidateID) == 0) {
		puts("Ops! Vennligst skriv inn kandidat-ID.");
		return;
	}
	
	/* Les oppgaven som skal vurderes */
	/* Valider oppgavenummer - evig loop til input er gyldig (hvis bruker taster 0 eller over 6 */
	while (TRUE) {
		GetIntegerInput("Skriv inn oppgavenummer (1-6): ", &iTaskNum);
		if (iTaskNum >= 1 && iTaskNum <= MAX_TASKS) {
			break;
		}
		puts("Ops! Oppgavenummer maa vaere mellom 1 til 6.");
	}
	
	/* Les antall poeng (0-100) - evig loop til input er gyldig (hvis bruker taster under 0 eller over 100) */
	while (TRUE) {
		GetIntegerInput("Skriv inn poeng (0-100): ", &iPoints);
		if (iPoints >= 0 && iPoints <= 100) {
			break;
		}
		puts("Ops! Poeng maa vaere mellom 0 til 100.");
	}
	
	/* Les begrunnelse for poeng */
	printf("Skriv inn begrunnelse: ");
	GetStringInput(szJustification, MAX_JUSTIFICATION);
	
	/* Kall paa SetGrade i examprog.c som setter poeng og begrunnelse */
	/* Marker som vurdert og oppdater total score hvis input er gyldig */
	if (SetGrade(pNodeHead, szCandidateID, iTaskNum,
			iPoints, szJustification) == TRUE) {
				printf("Vurdering er satt for kandidat '%s' paa task %d.\n", szCandidateID, iTaskNum);
	} else {
		puts("Ops! Kunne ikke sette karakter. Vennligst sjekk at kandidat-ID, oppgavenummer og poeng er gyldige!");
	}
}

/*** Print ut kandidater med spesifikk karakter *********************/
static void MenuPrintByGrade (NODEHEAD *pNodeHead) {
	/* Trenger liten buffer her da det kun trengs én bokstav */
	char szBuffer[10];
	char cGrade;
	
	/* Loop til input er gyldig (bruker kan kun skrive a, b, c, d, e og f) */
	while (TRUE) {
		printf("Skriv inn karakter (A-F): ");
		GetStringInput(szBuffer, sizeof(szBuffer));
		
		/* Haandtere streng input */
		/* I tilfelle bruker trykker enter med tom input - hopp tilbake til loop */
		if (strlen(szBuffer) == 0) {
			puts("Ops! Fyll inn en karakter mellom A til F.");
			continue;
		}
	
		/* Hente forste tegn fra input */
		cGrade = szBuffer[0];
		
		/* Konverter liten bokstav til stor for brukervennlighet */
		if (cGrade >= 'a' && cGrade <= 'f') {
			cGrade = cGrade - ('a' - 'A');
		}
		
		/* Hvis bruker taster inne andre bokstaver enn A til F */ 
		if (cGrade >= 'A' && cGrade <= 'F') {
			break;
		}
		puts("Ops! Karakter maa vaere mellom A til F.");
		
	}
	/* Funksjonskall i examprog.c - loope gjennom liste og print ut kandidater som har matchende karakter */
	PrintCandidatesByGrade(pNodeHead, cGrade);
}

/*** Print ut detaljert informasjon om en kandidat ******************/
static void MenuPrintOneCandidate (NODEHEAD *pNodeHead) {
	char szCandidateID[MAX_CANDIDATE_ID];
	
	printf("Skriv inn kandidaten sin ID: ");
	GetStringInput(szCandidateID, MAX_CANDIDATE_ID);
	
	/* Validere brukerinput */
	if (strlen(szCandidateID) == 0) {
		puts("Ops! Vennligst skriv inn Kandidat-ID.");
		return;
	}
	/* Kall funksjon i examprog.c som soker etter kandidaten og printer ut score, karakter og informasjon */
	PrintOneCandidate(pNodeHead, szCandidateID);
}

/*** SLUTT PAA FIL - menu.c *****************************************/
