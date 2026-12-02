#include "Libro.h"

void imprimirLibro(void *vlibro)
{
	if(!vlibro) return;
	Libro *libro = vlibro;
    //printf("%-18s | %-41s | %-25s | %d | %s",libro.isbn, libro.titulo,libro.autor,libro.fecha,libro.disponible);
	printf("%-18s | ",libro->isbn);
	printf("%-41s | ",libro->titulo);
	printf("%-25s | ",libro->autor);
	printf("%d | ",libro->fecha);
	if(libro->disponible)
		printf("DISPONIBLE");
	else
		printf("PRESTADO");
}

Acervo obtener_libros(void)
{
    static Libro libros[] = {
        {"978-3-16-148410-0", "El Quijote", "Miguel de Cervantes", 1605, 1},
        {"978-0-7432-7356-5", "1984", "George Orwell", 1949, 1},
        {"978-0-452-28423-4", "Matar a un ruisenor", "Harper Lee", 1960, 0},
        {"978-0-14-044926-6", "Crimen y castigo", "Fiodor Dostoyevski", 1866, 1},
        {"978-0-307-74118-4", "El gran Gatsby", "F. Scott Fitzgerald", 1925, 0},
        {"978-1-56619-909-4", "Orgullo y prejuicio", "Jane Austen", 1813, 1},
        {"978-0-553-21311-7", "Fahrenheit 451", "Ray Bradbury", 1953, 1},
        {"978-0-553-21311-8", "La Metamorfosis", "Franz Kafka", 1915, 0},
        {"978-0-7434-9757-3", "Los miserables", "Victor Hugo", 1862, 1},
        {"978-0-399-50128-5", "La sombra del viento", "Carlos Ruiz Zafon", 2001, 1},
        {"978-0-8129-8655-4", "Cien anos de soledad", "Gabriel Garcia Marquez", 1967, 1},
        {"978-0-7432-7356-6", "Brave New World", "Aldous Huxley", 1932, 0},
        {"978-0-399-15124-2", "El codigo Da Vinci", "Dan Brown", 2003, 1},
        {"978-0-316-76948-1", "It", "Stephen King", 1986, 0},
        {"978-0-316-76948-2", "El resplandor", "Stephen King", 1977, 1},
        {"978-0-06-112008-4", "El Hobbit", "J.R.R. Tolkien", 1937, 1},
        {"978-0-618-64015-7", "El Senor de los Anillos", "J.R.R. Tolkien", 1954, 1},
        {"978-0-14-028333-4", "Ulises", "James Joyce", 1922, 0},
        {"978-0-7432-7356-7", "Las aventuras de Sherlock Holmes", "Arthur Conan Doyle", 1892, 1},
        {"978-0-307-38926-3", "Dracula", "Bram Stoker", 1897, 0},
        {"978-0-452-28423-5", "Frankenstein", "Mary Shelley", 1818, 1},
        {"978-0-7432-7356-8", "Los juegos del hambre", "Suzanne Collins", 2008, 1},
        {"978-1-4516-7321-1", "Los hombres que no amaban a las mujeres", "Stieg Larsson", 2005, 1},
        {"978-0-7653-4624-8", "Duna", "Frank Herbert", 1965, 0},
        {"978-0-307-28018-2", "La carretera", "Cormac McCarthy", 2006, 1},
        {"978-0-7475-3269-9", "Harry Potter y la piedra filosofal", "J.K. Rowling", 1997, 1},
        {"978-0-7475-3849-3", "Harry Potter y la camara secreta", "J.K. Rowling", 1998, 1},
        {"978-0-7475-4215-6", "Harry Potter y el prisionero de Azkaban", "J.K. Rowling", 1999, 1},
        {"978-0-7475-4624-6", "Harry Potter y el caliz de fuego", "J.K. Rowling", 2000, 1},
        {"978-0-7475-5100-5", "Harry Potter y la Orden del Fenix", "J.K. Rowling", 2003, 0},
        {"978-0-7475-8108-4", "Harry Potter y el misterio del principe", "J.K. Rowling", 2005, 1},
        {"978-0-545-01022-1", "Harry Potter y las Reliquias de la Muerte", "J.K. Rowling", 2007, 1},
        {"978-0-399-15834-6", "El nombre del viento", "Patrick Rothfuss", 2007, 1},
        {"978-0-7564-0714-2", "El temor de un hombre sabio", "Patrick Rothfuss", 2011, 0},
        {"978-0-553-21311-9", "La naranja mecanica", "Anthony Burgess", 1962, 1},
        {"978-0-7432-7356-9", "American Gods", "Neil Gaiman", 2001, 0},
        {"978-0-307-74327-1", "El silencio de los corderos", "Thomas Harris", 1988, 1},
        {"978-0-553-26317-5", "El perfume", "Patrick Suskind", 1985, 0},
        {"978-0-14-243717-9", "Moby Dick", "Herman Melville", 1851, 1},
        {"978-0-307-38927-0", "El cuento de la criada", "Margaret Atwood", 1985, 1},
        {"978-0-00-752550-8", "El problema de los tres cuerpos", "Liu Cixin", 2008, 0},
        {"978-0-14-144167-2", "Grandes esperanzas", "Charles Dickens", 1861, 1},
        {"978-0-7432-7356-1", "El extranjero", "Albert Camus", 1942, 1},
        {"978-0-06-085052-4", "El retrato de Dorian Gray", "Oscar Wilde", 1890, 0},
        {"978-0-618-00221-0", "La historia interminable", "Michael Ende", 1979, 1},
        {"978-0-7432-7356-2", "Los pilares de la Tierra", "Ken Follett", 1989, 1},
        {"978-0-7432-7356-3", "El medico", "Noah Gordon", 1986, 0},
        {"978-0-375-72463-7", "La ladrona de libros", "Markus Zusak", 2005, 1},
        {"978-0-06-231500-7", "Mil soles esplendidos", "Khaled Hosseini", 2007, 0},
        {"978-0-385-35139-2", "La chica del tren", "Paula Hawkins", 2015, 1}
    };
	
	Acervo temp = {sizeof(libros)/sizeof(Libro),&libros[0]};
    return temp;
}



int compararTitulo(void *a,void *b)
{
	return strcmp( ((Libro*)a)->titulo , ((Libro*)b)->titulo );
}


// FOLDING 

int foldingIsbn(void *dato)
{
	char *isbn = ((Libro*)dato)->isbn;
	unsigned int key = 0,bloque = 0;
	int digitos = 0;
	for(int i = 0; isbn[i]!='\0'; i++)
	{
		if(isbn[i]>='0' && isbn[i]<='9')
		{
			bloque = bloque*10 + (isbn[i]-'0');
			digitos++;
			if(digitos%3 == 0)
			{
				key += bloque;
				bloque = 0;
			}
		}
	}
	key += bloque;
	return key & 0x7FFFFFFF;
}

int foldingTitulo(void *data)
{
	char *cadena = ((Libro*)data)->titulo;
	int key = 0,sector = 1,sumatoria = 0;
	for(int i = 0; cadena[i]!='\0'; i++)
	{
		sumatoria += cadena[i];
		if( i!=0 && (i+1)%3 == 0)
		{
			key += sector*sumatoria;
			sumatoria = 0;
			sector++;
		}
	}
	key += sector*sumatoria;
	return key;
}

int foldingAutor(void *dato)
{
	char *cad = ((Grupo*)dato)->texto;
	unsigned int key = 0,bloque = 0;
	for(int i = 0; cad[i]!='\0'; i++)
	{
		bloque = bloque*128 + mayus(cad[i]);
		if((i+1)%4 == 0)
		{
			key += bloque;
			bloque = 0;
		}
	}
	key += bloque;
	return key & 0x7FFFFFFF;
}

int foldingNumero(void *dato)
{
	int numero = ((Grupo*)dato)->numero;
	return (numero < 0) ? -numero : numero;
}


// COMPARACIONES

int compararIsbn(void *a,void *b)
{
	return strcmp(((Libro*)a)->isbn,((Libro*)b)->isbn);
}

int compararAutor(void *a,void *b)
{
	return strcmpIC(((Grupo*)a)->texto,((Grupo*)b)->texto);
}

int compararNumero(void *a,void *b)
{
	int x = ((Grupo*)a)->numero,y = ((Grupo*)b)->numero;
	return (x > y) - (x < y);
}

//Orden por titulo
int cmpTitulo(void *a,void *b)
{
	Libro *x = a,*y = b;
	int r = strcmpIC(x->titulo,y->titulo);
	if(r == 0)
		r = strcmp(x->isbn,y->isbn);
	return r;
}

//Orden por fecha y luego por titulo
int cmpFechaTitulo(void *a,void *b)
{
	Libro *x = a,*y = b;
	if(x->fecha != y->fecha)
		return (x->fecha > y->fecha) ? 1 : -1;
	return cmpTitulo(a,b);
}

//Orden por autor y luego por titulo
int cmpAutorTitulo(void *a,void *b)
{
	Libro *x = a,*y = b;
	int r = strcmpIC(x->autor,y->autor);
	if(r == 0)
		r = cmpTitulo(a,b);
	return r;
}

void imprimirLinea(void *libro)
{
	printf("\n");
	imprimirLibro(libro);
}


// UTILERIAS 

char mayus(char c)
{
	if(c>='a' && c<='z')
		return c-32;
	return c;
}

void copiarCadena(char *destino,char *origen,int tam)
{
	int i;
	for(i = 0; i < tam-1 && origen[i]!='\0'; i++)
		destino[i] = origen[i];
	destino[i] = '\0';
}

Grupo claveTexto(char *texto)
{
	Grupo g;
	memset(&g,0,sizeof(Grupo));
	copiarCadena(g.texto,texto,MAX_TITULO);
	return g;
}

Grupo claveNumero(int numero)
{
	Grupo g;
	memset(&g,0,sizeof(Grupo));
	g.numero = numero;
	return g;
}

void iniciarResultados(Arbol *arbol,fn_comparar comparar)
{
	arbol->raiz = NULL;
	arbol->cant = 0;
	arbol->comparar = comparar;
	arbol->imprimir = imprimirLinea;
	arbol->orden = ASCENDENTE;
}

void rangoAArbol(HashQTable *t,int inicio,int fin,Arbol *arbol)
{
	for(int k = inicio; k <= fin; k++)
	{
		Grupo clave = claveNumero(k);
		Grupo *g = fn_searchKey(t,&clave);
		if(g)
			for(int i = 0; i < g->cant; i++)
				insertarArbolO(arbol,g->libros[i]);
	}
}

int mostrarArbol(Arbol *arbol)
{
	int cantidad = (int)arbol->cant;
	if(cantidad > 0)
	{
		imprimirOrden(*arbol,arbol->imprimir,ORDEN);  //inorden: de forma ascendente
		printf("\n\n %d libro(s) encontrado(s)\n",cantidad);
	}
	liberarArbol(arbol,NULL);  //NULL: solo se liberan los nodos, los libros siguen en el acervo
	return cantidad;
}


// TABLAS HASH DEL ACERVO 

int iniciarTablas(Tablas *t)
{
	if(!iniciarHashQ(&t->isbn,TAM_TABLA,LIM_MIN,LIM_MAX,foldingIsbn,compararIsbn,imprimirLibro)) return 0;
	if(!iniciarHashQ(&t->titulo,TAM_TABLA,LIM_MIN,LIM_MAX,foldingTitulo,compararTitulo,imprimirLibro)) return 0;
	if(!iniciarHashQ(&t->autor,TAM_TABLA,LIM_MIN,LIM_MAX,foldingAutor,compararAutor,NULL)) return 0;
	if(!iniciarHashQ(&t->ano,TAM_TABLA,LIM_MIN,LIM_MAX,foldingNumero,compararNumero,NULL)) return 0;
	if(!iniciarHashQ(&t->iniTitulo,TAM_TABLA,LIM_MIN,LIM_MAX,foldingNumero,compararNumero,NULL)) return 0;
	if(!iniciarHashQ(&t->iniAutor,TAM_TABLA,LIM_MIN,LIM_MAX,foldingNumero,compararNumero,NULL)) return 0;
	return 1;
}


void cargarLibros(Tablas *t,Acervo acervo)
{
	for(size_t i = 0; i < acervo.cantidad; i++)
	{
		Libro *libro = acervo.libros+i;
		fn_insertKey(&t->isbn,libro);
		ajustarAlInsertarHashQ(&t->isbn);
		fn_insertKey(&t->titulo,libro);
		ajustarAlInsertarHashQ(&t->titulo);
		agregarEnGrupo(&t->autor,claveTexto(libro->autor),libro);
		agregarEnGrupo(&t->ano,claveNumero(libro->fecha),libro);
		agregarEnGrupo(&t->iniTitulo,claveNumero(mayus(libro->titulo[0])),libro);
		agregarEnGrupo(&t->iniAutor,claveNumero(mayus(libro->autor[0])),libro);
	}
	remap(&t->isbn);
	remap(&t->titulo);
	remap(&t->autor);
	remap(&t->ano);
	remap(&t->iniTitulo);
	remap(&t->iniAutor);
}

void liberarGrupo(void *grupo)
{
	Grupo *g = grupo;
	free(g->libros);
	free(g);
}

void liberarTablas(Tablas *t)
{
	liberarHashQ(&t->isbn,NULL);      //los libros siguen en el acervo
	liberarHashQ(&t->titulo,NULL);
	liberarHashQ(&t->autor,liberarGrupo);
	liberarHashQ(&t->ano,liberarGrupo);
	liberarHashQ(&t->iniTitulo,liberarGrupo);
	liberarHashQ(&t->iniAutor,liberarGrupo);
}

int agregarEnGrupo(HashQTable *t,Grupo clave,Libro *libro)
{
	Grupo *g = fn_searchKey(t,&clave);
	if(!g)
	{
		g = malloc(sizeof(Grupo));
		if(!g)
			return 0;
		*g = clave;
		g->libros = malloc(sizeof(Libro*));
		g->cant = 0;
		if(!g->libros)
		{
			free(g);
			return 0;
		}
		fn_insertKey(t,g);
		ajustarAlInsertarHashQ(t);
	}
	else
	{
		Libro **aux = realloc(g->libros,sizeof(Libro*)*(g->cant+1));
		if(!aux)
			return 0;
		g->libros = aux;
	}
	g->libros[g->cant++] = libro;
	return 1;
}

void quitarDeGrupo(HashQTable *t,Grupo clave,Libro *libro)
{
	Grupo *g = fn_searchKey(t,&clave);
	int i = 0;
	if(!g)
		return;
	while(i < g->cant && g->libros[i]!=libro)
		i++;
	if(i == g->cant)
		return;
	for(; i < g->cant-1; i++)
		g->libros[i] = g->libros[i+1];
	g->cant--;
	if(g->cant == 0)
	{
		fn_deleteKey(t,&clave);
		free(g->libros);
		free(g);
		ajustarAlEliminarHashQ(t,TAM_MINIMO);
	}
}

Libro* eliminarLibro(Tablas *t,char *isbn)
{
	Libro clave;
	Libro *libro;
	memset(&clave,0,sizeof(Libro));
	copiarCadena(clave.isbn,isbn,MAX_ISBN);

	libro = fn_deleteKey(&t->isbn,&clave);
	if(!libro)
		return NULL;
	ajustarAlEliminarHashQ(&t->isbn,TAM_MINIMO);

	memset(&clave,0,sizeof(Libro));
	copiarCadena(clave.titulo,libro->titulo,MAX_TITULO);
	fn_deleteKey(&t->titulo,&clave);
	ajustarAlEliminarHashQ(&t->titulo,TAM_MINIMO);

	quitarDeGrupo(&t->autor,claveTexto(libro->autor),libro);
	quitarDeGrupo(&t->ano,claveNumero(libro->fecha),libro);
	quitarDeGrupo(&t->iniTitulo,claveNumero(mayus(libro->titulo[0])),libro);
	quitarDeGrupo(&t->iniAutor,claveNumero(mayus(libro->autor[0])),libro);
	return libro;
}

void mostrarEstadoTablas(Tablas *t)
{
	estadoHashQ("ISBN",&t->isbn);
	estadoHashQ("Titulo",&t->titulo);
	estadoHashQ("Autor",&t->autor);
	estadoHashQ("Anio",&t->ano);
	estadoHashQ("Iniciales titulo",&t->iniTitulo);
	estadoHashQ("Iniciales autor",&t->iniAutor);
	printf("\n");
}


// BUSQUEDAS

int buscarIsbn(Tablas *t,char *isbn)
{
	Libro clave;
	Libro *libro;
	memset(&clave,0,sizeof(Libro));
	copiarCadena(clave.isbn,isbn,MAX_ISBN);
	libro = fn_searchKey(&t->isbn,&clave);
	if(!libro)
		return 0;
	printf("\n");
	imprimirLibro(libro);
	printf("\n");
	return 1;
}

int buscarTitulo(Tablas *t,char *titulo)
{
	Libro clave;
	Libro *libro;
	memset(&clave,0,sizeof(Libro));
	copiarCadena(clave.titulo,titulo,MAX_TITULO);
	libro = fn_searchKey(&t->titulo,&clave);
	if(!libro)
		return 0;
	printf("\n");
	imprimirLibro(libro);
	printf("\n");
	return 1;
}

int buscarTituloRango(Tablas *t,char inicial,char final)
{
	Arbol arbol;
	int ini = mayus(inicial),fin = mayus(final),aux;
	if(ini > fin)
	{
		aux = ini;
		ini = fin;
		fin = aux;
	}
	iniciarResultados(&arbol,cmpTitulo);
	rangoAArbol(&t->iniTitulo,ini,fin,&arbol);
	return mostrarArbol(&arbol);
}

int buscarAutor(Tablas *t,char *autor)
{
	Arbol arbol;
	Grupo clave = claveTexto(autor);
	Grupo *g = fn_searchKey(&t->autor,&clave);
	iniciarResultados(&arbol,cmpFechaTitulo);
	if(g)
		for(int i = 0; i < g->cant; i++)
			insertarArbolO(&arbol,g->libros[i]);
	return mostrarArbol(&arbol);
}

int buscarAutorRango(Tablas *t,char inicial,char final)
{
	Arbol arbol;
	int ini = mayus(inicial),fin = mayus(final),aux;
	if(ini > fin)
	{
		aux = ini;
		ini = fin;
		fin = aux;
	}
	iniciarResultados(&arbol,cmpAutorTitulo);
	rangoAArbol(&t->iniAutor,ini,fin,&arbol);
	return mostrarArbol(&arbol);
}

int buscarFecha(Tablas *t,int ano)
{
	Arbol arbol;
	Grupo clave = claveNumero(ano);
	Grupo *g = fn_searchKey(&t->ano,&clave);
	iniciarResultados(&arbol,cmpTitulo);
	if(g)
		for(int i = 0; i < g->cant; i++)
			insertarArbolO(&arbol,g->libros[i]);
	return mostrarArbol(&arbol);
}

int buscarFechaRango(Tablas *t,int inicio,int fin)
{
	Arbol arbol;
	int aux;
	if(inicio > fin)
	{
		aux = inicio;
		inicio = fin;
		fin = aux;
	}
	if(inicio < 0) inicio = 0;    
	if(fin > 9999) fin = 9999;
	iniciarResultados(&arbol,cmpFechaTitulo);
	rangoAArbol(&t->ano,inicio,fin,&arbol);
	return mostrarArbol(&arbol);
}