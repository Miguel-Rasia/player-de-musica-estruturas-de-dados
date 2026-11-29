typedef struct lista lista;
typedef struct iterador iterador;

lista * lista_Create();

void lista_Destroy(lista *playlist);

int lista_IsEmpty(lista *playlist);

int lista_Size(lista *playlist);

int lista_Push_Front(lista *playlist, void *data);

int lista_Push_Back(lista *playlist, void *data);

int lista_Pop_Front(lista *playlist);

int lista_Pop_Back(lista *playlist);

void * lista_Front(lista *playlist);

void * lista_Back(lista *playlist);


iterador * iterador_Create(lista *playlist);

int iterador_Next(iterador *iter);

int iterador_Previous(iterador *iter);

void * iterador_Get(iterador *iter);

void iterador_Destroy(iterador *iter);