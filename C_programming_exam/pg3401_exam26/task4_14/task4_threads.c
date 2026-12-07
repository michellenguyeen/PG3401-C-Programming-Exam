/* This file has been created by EWA, and is part of task 4 on the exam for PG3401 2026*/

/*--------------------------------------------------------------------------------------

PROSJEKT:		PG3401 EKSAMEN - VAAR 2026 - OPPGAVE 4
KANDIDATNR.:	14
BESKRIVELSE:	PROGRAM FOR THREADING
					* DEL 1: Leser tall fra fil som kommandolinje-argument, finner 
								primtall med to worker threads. Mutex er lagt inn for aa
								beskytte ressurser mot race conditions. Tallene legges 
								til en linked list som printes ut via hovedtraaden naar
								begge worker threads er ferdige.
					
					* DEL 2: Begge traader soker gjennom primtallene og prover aa dekryptere
								task4_code.bin med hvert primtall som nokkel. Naar en traad
								finner riktig nokkel vil den sjekke om de forste 5 tegnene
								er "BENGT". Hvis "BENGT" blir funnet, blir piFound sitt flagg
								satt til TRUE, signaliserer til den andre traaden via pthread_-
								cond_broadcast slik at den avsluttes, lagrer den dekrypterte
								filen og checksum til disk. Den andre traaden sjekker piFound
								sitt flagg og avslutter naar den er satt. pMFound-mutex beskytter
								flagget slik at ingen traader overskriver hverandre.
								Traadene stopper naar en fil er tom eller naar riktig nokkel
								er funnet.
--------------------------------------------------------------------------------------*/

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*** Headerfil del 1 ******************************************************************/
#include "task4_prime.h"

/*** EWA's filer - Del 2 **********************************************************/
#include "xtea.c"

/*** IP-checksum basert paa EWA sin ipc.c *********************************************/
/* Jeg har valgt aa ikke inkludere ipc.c direkte da den har size_t og short word 
deklarert inne i for loopen (C99-syntax) og siden jeg valgte aa beholde C89-flagget i
makefile min, valgte jeg derfor aa ikke endre direkte paa EWA's fil. Jeg har derfor
skrevet funksjonen her med variabler overst for aa gjore den C89-kompatibelt */
unsigned int tcp_checksum(const unsigned char * data, size_t length) {
	unsigned int sum = 0;
	size_t i = 0;
	short word = 0;
	
	for (i = 0; i < length; i += 2) {
		word = (short)(data[i] << 8);
		if (i + 1 < length) {
			word |= data[i + 1];
		}
		sum += (unsigned int)(unsigned short)word;
		if (sum > 0xFFFF) {
			sum = (sum & 0xFFFF) + 1;
		}
	}
	return ~sum;
}

/* For bedre lesbarhet */
/* Nodvendig for kompilering da "true" ikke finnes i C89 */ 
#define TRUE 1
#define FALSE 0

struct PGPRIMENUMBER {
   unsigned int uiPrime;
   /* En peker saa jeg endret fra next til pNext pga. Hungarian Notation */
   struct PGPRIMENUMBER* pNext;
};

/* Istedenfor aa returnere 1, 2, 3, returneres beskrivende navn for bedre lesbarhet */
/* Enum for returverdier */
typedef enum _STATUS {
	SUCCESS = 0, 			/* Hvis program kjorer feilfritt */
	ERROR_FILE = 1,		/* Hvis fil ikke kunne aapnes */
	ERROR_MUTEX = 2,		/* Hvis mutex ikke kunne initialiseres */
	ERROR_THREAD = 3		/* Hvis traad ikke kunne opprettes */
} STATUS;


/*** Sender parametere til traadfunksjonen ********************************/
/*** Pakker alle delte ressurser som worker traadene trenger i en struct */
/*** Erstatter globale variabler (som er fyfy) */
typedef struct _THREAD_DATA {
	FILE *pInputFile; 							/* Peker til inputfil */
	struct PGPRIMENUMBER **ppPrimeList;		/* Dobbelpeker til primtall liste */
	pthread_mutex_t *pMFile;					/* Mutexbeskyttelse ved fillesing */
	pthread_mutex_t *pMList;					/* Mutexbeskyttelse ved skriving til liste */
	
	int *piFound;									/* Hvis riktig nokkel er funnet - Flagg 1 */
	pthread_mutex_t *pMFound;					/* Mutexbeskyttelse for flagget piFound */
	pthread_cond_t *pCFound;					/* Signaliserer traader */
} THREAD_DATA;

/*** DEL 2 ****************************************************************/
static void DecryptFile (unsigned int uiPrime, THREAD_DATA *pData) {
	FILE *pCodeFile = NULL; 					/* Pointer til kryptert inputfil */
	FILE *pOutputFile = NULL;					/* Pointer til dekryptert outputfil */
	FILE *pHashFile = NULL;						/* Pointer til hash outputfil */
	unsigned char *pszBuffer = NULL;			/* Buffer for kryptert data */
	unsigned char *pszOutput = NULL;			/* Buffer for dekryptert data */
	unsigned int auiDecryptKey[4] = {0};	/* Nokkel til tean() */
	unsigned int auiInput[2] = {0};			/* Input til tean() */
	unsigned int auiOutput[2] = {0};			/* Output til tean() */
	unsigned int uiCheckSum = 0;				/* IP-checksum */
	long iFileSize = 0;							/* Storrelse paa kryptert fil */
	long i = 0;										/* Tellevariabel for loop */
	
	/* Aapne kryptert fil for lesing i binary */
	pCodeFile = fopen("task4_code.bin", "rb");
	if (pCodeFile == NULL) {
		puts("ERROR: Kunne ikke aapne task4_code.bin");
		return;
	}
	
	/* Finn storrelse ved aa lese posisjon paa slutten */
	fseek(pCodeFile, 0, SEEK_END);
	iFileSize = ftell(pCodeFile);
	fseek(pCodeFile, 0, SEEK_SET);
	
	/* Valider filstorrelse - tean() 8 bytes om gangen */
	if (iFileSize <= 0 || iFileSize % 8 != 0) {
		puts("ERROR: Ugyldig filstorrelse");
		fclose(pCodeFile);
		return;
	}
	
	/* Alloker buffer for data */
	pszBuffer = (unsigned char *) malloc((unsigned int) iFileSize);
	pszOutput = (unsigned char *) malloc((unsigned int) iFileSize + 1);
	
	if (pszBuffer == NULL || pszOutput == NULL) {
		puts("ERROR: Minneallokering feilet");
		free(pszBuffer);
		free(pszOutput);
		fclose(pCodeFile);
		return;
	}
	
	/* Nullstill begge bufferet for aa unngaa soppelverdier */
	memset(pszBuffer, 0, (unsigned int) iFileSize);
	memset(pszOutput, 0, (unsigned int) iFileSize + 1);
	
	/* Les kryptert fil inn i buffer */
	if ((long)fread(pszBuffer, 1, (unsigned int) iFileSize, pCodeFile) != iFileSize) {
		puts("ERROR: Kunne ikke lese task4_code.bin");
		free(pszBuffer);
		pszBuffer = NULL;
		free(pszOutput);
		pszOutput = NULL;
		fclose(pCodeFile);
		return;
	}
	fclose(pCodeFile);
	pCodeFile = NULL;
	
	/* Bygg nokkel med primtallet */
	auiDecryptKey[0] = uiPrime;
	auiDecryptKey[1] = uiPrime;
	auiDecryptKey[2] = uiPrime;
	auiDecryptKey[3] = uiPrime;
	
	/* Dekrypter filen 8 bytes om gangen */
	for (i = 0; i < iFileSize; i += 8) {
		memset(auiInput, 0, sizeof(auiInput));
		memset(auiOutput, 0, sizeof(auiOutput));
		
		/* Kopier 8 bytes fra buffer til input */
		memcpy(auiInput, pszBuffer + i, 8);
		
		/* Dekrypter med tean() */
		tean(auiInput, auiOutput, auiDecryptKey, -32);
		
		/* Kopier dekryptert resultat til output */
		memcpy(pszOutput + i, auiOutput, 8);
	}
	/* Nullterminering */
	pszOutput[iFileSize] = '\0';
	
	/* Sjekk om de forste 5 tegnene er "BENGT" */
	/* Frigjor minne og returner hvis feil nokkel */
	if (strncmp((char *) pszOutput, "BENGT", 5) != 0) {
		free(pszBuffer);
		pszBuffer = NULL;
		free(pszOutput);
		pszOutput = NULL;
		return;
	}
	printf("\n ~ ~ ~ NOKKEL ER FUNNET! :-) Primtall: %u ~ ~ ~\n", uiPrime);
	
	/* Laas found flagg og sjekk om en annen traad har funnet nokkelen */
	pthread_mutex_lock(pData -> pMFound);
	
	if (*(pData -> piFound) == TRUE) {
		/* Annen traad fant nokkelen forst - frigjor og returner */
		pthread_mutex_unlock(pData -> pMFound);
		free(pszBuffer);
		pszBuffer = NULL;
		free(pszOutput);
		pszOutput = NULL;
		return;
	}
	/* Sett flagg slik at andre traader vet at nokkel er funnet */
	*(pData -> piFound) = TRUE;
	
	/* Signaliser at alle ventede traader kan avslutte */
	pthread_cond_broadcast(pData -> pCFound);
	pthread_mutex_unlock(pData -> pMFound);
	
	/* Lagre dekryptert resultat til task4_plain.txt */
	pOutputFile = fopen("task4_plain.txt", "w");
	if (pOutputFile == NULL) {
		puts("ERROR: Kunne ikke opprette task4_plain.txt");
		free(pszBuffer);
		pszBuffer = NULL;
		free(pszOutput);
		pszOutput = NULL;
		return;
	}
	fwrite(pszOutput, 1, (unsigned int) iFileSize, pOutputFile);
	fclose(pOutputFile);
	pOutputFile = NULL;
	puts("Dekryptert fil er lagret!");
	
	/* Beregn IP-checksum av dekryptert data */
	uiCheckSum = tcp_checksum(pszOutput, (unsigned int) iFileSize);
	
	/* Lagre checksum til task4_plain.hash */
	pHashFile = fopen("task4_plain.hash", "w");
	if (pHashFile == NULL) {
		puts("ERROR: Kunne ikke opprette task4_plain.hash");
		free(pszBuffer);
		pszBuffer = NULL;
		free(pszOutput);
		pszOutput = NULL;
		return;
	}
	fprintf(pHashFile, "%u\n", uiCheckSum);
	fclose(pHashFile);
	pHashFile = NULL;
	printf("Checksum er lagret! (checksum: %u)\n", uiCheckSum );
	
	/* Frigjor minne for aa unngaa minnelekkasje */
	free(pszBuffer);
	pszBuffer = NULL;
	free(pszOutput);
	pszOutput = NULL;
}

/* arg til pvArg (pointer to void) pga. Hungarian Notation */
void* threadFunction (void* pvArg) {
	THREAD_DATA *pData = NULL;
   unsigned int auiNumbers[10] = {0};
   int iNumbersRead = 0;
   int iIndex = 0;
   struct PGPRIMENUMBER* newNode = NULL;
   
   /* Caster void* parameter til THREAD_DATA for aa hente delte ressurser */
   pData = (THREAD_DATA *) pvArg;
   
   /* Nullstille array for aa unngaa soppelverdi i minnet */
   memset(auiNumbers, 0, sizeof(auiNumbers));
	
	/* stdbool.h var ikke inkludert overst i filen og finnes ikke i C89-standard, men i C99 
		(kilde hentet fra www.w3schools.com/c/c_booleans.php) */
	/* Derfor endret jeg true til TRUE (preprocessor directive) */
	/* Looper gjennom til ingen flere tall aa lese fra filen */
   while (TRUE) {
      iNumbersRead = 0;
      
      /* DEL 2 */
      /* Sjekk om annen traad har funnet nokkel */
      /* Hvis ja: traad kan avslutte */
      pthread_mutex_lock(pData -> pMFound);
      if (*(pData -> piFound) == TRUE) {
      	pthread_mutex_unlock(pData -> pMFound);
      	break;
      }
      pthread_mutex_unlock(pData -> pMFound);
      
      /* Mutex Lock - Beskytter lesing fra fil */
      /* Losningen er at mutex sikrer at kun 1 traad leses fra filen om gangen 
      	slik at naar den ene traaden har mutex, maa den andre vente til mutex
      	er blitt frigjort for den kan starte aa lese. Uten mutex hadde begge
      	traader overskrivet hverandre og gitt feil resultater */
      pthread_mutex_lock(pData -> pMFile);
      
      while (iNumbersRead < 10) {
      	/* pData -> pInputFile erstatter global */
      	/* Endret fra %d til %u fordi auiNumbers er unsigned int */
         if (fscanf(pData -> pInputFile, "%u", &(auiNumbers[iNumbersRead])) == 1) {
            iNumbersRead++;
         }
         else {
            break;
         }
      }
      
      /* Mutex unlock - Frigjor mutex etter lesing er ferdig! */
      pthread_mutex_unlock(pData -> pMFile);
      
      /* Hvis ingen flere tall aa lese saa avslutt traad */
      if (iNumbersRead == 0) {
         break;
      }
		
		/* Legg primtall i delt linked list */
      for (iIndex = 0; iIndex < iNumbersRead; iIndex++) {
         if (isPrime(auiNumbers[iIndex])) {
            newNode = (struct PGPRIMENUMBER*) malloc(sizeof(struct PGPRIMENUMBER));
            if (newNode != NULL) {
               memset(newNode, 0, sizeof(struct PGPRIMENUMBER)); /* Nullstille node */
               newNode -> uiPrime = auiNumbers[iIndex];
               
               /* Mutex lock - Beskytter skriving til delt liste */
               /* Losningen er at mutex sikrer at kun én traad kan legge til en node i listen
               	om gangen mens den andre traaden maa vente til mutex er frigjort for den
               	kan legge til sin node. Uten mutex hadde begge traader endret pekere samtidig
               	og foraarsaket problemkraesj eller noder som kan forsvinne */
               pthread_mutex_lock(pData -> pMList);
               
               /* pPrimeList erstattet fordi den naa sendes via THREAD_DATA */
               /* Ikke global lenger */
               newNode->pNext = *(pData -> ppPrimeList);
               *(pData->ppPrimeList) = newNode;
               newNode = NULL; /* Sette til NULL etter bruk for aa unngaa dangling pointer */
               
               /* Mutex unlock - Frigjor mutex liste etter skriving er ferdig! */
               pthread_mutex_unlock(pData -> pMList);
            }
            
            /* DEL 2 */
            /* Prov aa dekrypter med primtallet som nokkel */
            /* Sjekk om en annen traad har funnet nokkelen */
            pthread_mutex_lock(pData -> pMFound);
            if (*(pData -> piFound) == TRUE) {
            	pthread_mutex_unlock(pData -> pMFound);
            	return NULL;
            }
            pthread_mutex_unlock(pData -> pMFound);
            
            /* Prov XTEA dekryptering med dette primtallet */
            DecryptFile(auiNumbers[iIndex], pData);
         }
      }
   }
   return NULL;
}

int main(int iArgc, char* apszArgv[]){
   pthread_t thread1;
   pthread_t thread2;
   
   /* Mutex - Del 1: en for fil og en for liste */
   /* For bedre ytelse enn kun en felles da traadene kan lese
   	fra fil og skrive til liste uavhengige av hverandre */
   pthread_mutex_t mMFile;
   pthread_mutex_t mMList;
   pthread_mutex_t mMFound; /* DEL 2 */
   
   /* Condition variable for signalering mellom traadene */
   /* Signal for at nokkelen er funnet */
   pthread_cond_t cFound;

   struct PGPRIMENUMBER* pPtr = NULL;
   
   /* Flyttet pPrimeList fra global inn til main som lokal variabel */
   struct PGPRIMENUMBER* pPrimeList = NULL;
   
   /* Sender lokale variabler til traadene */
   THREAD_DATA tData;
   
   /* DEL 2 */
   int iFound = FALSE;
   
   int rc = 0;

	/* Sjekker at filnavn er gitt som kommandolinje istedenfor hardkodet filnavn */
	/* argc: antall argumenter
		argv[0]: navn paa program
		argv[1]: forste argument fra brukeren */
   if (iArgc < 2) {
   	printf("Vennligst bruk: %s <filnavn>\n", apszArgv[0]);
   	printf("Ex.: ./task4_threads task4_primes.txt\n"); /* La inn print for eksempel */
   	return ERROR_FILE;
   }
   
   /* Aapne fil fra kommandolinje-argument med argv[1] istedenfor hardkodet "task4_primes.txt" */
   tData.pInputFile = fopen(apszArgv[1], "r");
   if (tData.pInputFile == NULL) {
   	printf("ERROR: Kunne ikke aapne filen '%s'.\n", apszArgv[1]);  
   	return ERROR_FILE;
   }

	/* Initialiserer mutex med pthread_mutex_init for full kontroll over initialiseringen */
	/* Tryggere enn PTHREAD_MUTEX_INITIALIZER som ikke gir mulighet for aa sjekke om det gikk bra */
	if (pthread_mutex_init(&mMFile, NULL) != 0) {
		printf("ERROR: Kunne ikke initialisere mutex for filen.\n");
		fclose(tData.pInputFile);
		return ERROR_MUTEX;
	}
	
	if (pthread_mutex_init(&mMList, NULL) != 0) {
		printf("ERROR: Kunne ikke initialisere mutex for listen\n");
		/* mMFile ble initialisert over og maa destrueres for return for aa unngaa lekkasje */
		/* pthread_mutex_init maa folges av destroy */
		pthread_mutex_destroy(&mMFile);
		fclose(tData.pInputFile);
		return ERROR_MUTEX;
	}
	
	/* DEL 2 */
	/* Initialiser mutex for found-flagg */
	if (pthread_mutex_init(&mMFound, NULL) != 0) {
		puts("ERROR: Kunne ikke initialisere mutex for found");
		pthread_mutex_destroy(&mMFile);
		pthread_mutex_destroy(&mMList);
		fclose(tData.pInputFile);
		return ERROR_MUTEX;
	}
	
	/* DEL 2 */
	/* Initialiser condition variable for signalering mellom traader */
	if (pthread_cond_init(&cFound, NULL) != 0) {
		puts("ERROR: Kunne ikke initialisere condition variable");
		pthread_mutex_destroy(&mMFile);
		pthread_mutex_destroy(&mMList);
		pthread_mutex_destroy(&mMFound);
		fclose(tData.pInputFile);
		return ERROR_MUTEX;
	}
	
	/* Alle delte ressurser er samlet og sendt til traader */
	tData.ppPrimeList = &pPrimeList;
	tData.pMFile = &mMFile;
	tData.pMList = &mMList;
	tData.piFound = &iFound; /* DEL 2 */
	tData.pMFound = &mMFound; /* DEL 2 */
	tData.pCFound = &cFound; /* DEL 2 */

	/* &tData sendes istedenfor 1L siden THREAD_DATA inneholder delte ressurser */
	rc = pthread_create(&thread1, NULL, threadFunction, (void*)&tData);
	if (rc != 0) {
		/* Lagt til printf for aa informere bruker om traad feilet */
		printf("ERROR: Kunne ikke opprette traad 1\n");
		fclose(tData.pInputFile);
		return ERROR_THREAD;
	}
	/* &tData sendes istedenfor 2L */
	rc = pthread_create(&thread2, NULL, threadFunction, (void*)&tData);
	if (rc != 0) {
		/* Lagt til printf for aa informere bruker om traad feilet */
		printf("ERROR: Kunne ikke opprette traad 2\n"); 
		pthread_join(thread1, NULL);
		fclose(tData.pInputFile);
		return ERROR_THREAD;
	}

	pthread_join(thread1, NULL);
	pthread_join(thread2, NULL);

	/* La inn tData paa fclose da tidligere "fInputFile" ikke lenger er global */
	fclose(tData.pInputFile);
		
	/* Destruerer mutex etter bruk for aa frigjore ressurser! */
	pthread_mutex_destroy(&mMFile);
	pthread_mutex_destroy(&mMList);
	pthread_mutex_destroy(&mMFound); /* DEL 2 */
	pthread_cond_destroy(&cFound); /* DEL 2 */

	printf("\r\nPrime numbers found : \r\n");
	pPtr = pPrimeList;
	while (pPtr != NULL) {
		/* Endret fra %d til %u fordi uiPrime er unsigned int */
		/* Store tall kan bli feil output med %d */
		printf("%u\r\n", pPtr->uiPrime);
		pPtr = pPtr->pNext;
	}

	while (pPrimeList != NULL) {
		pPtr = pPrimeList;
		pPrimeList = pPrimeList->pNext;
		free(pPtr); pPtr = NULL;
	}

	return SUCCESS;
}

/*** SLUTT PAA FIL - task4_threads.c ********************************/
