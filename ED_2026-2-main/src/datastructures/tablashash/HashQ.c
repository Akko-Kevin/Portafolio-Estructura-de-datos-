#include "HashQ.h"

#define LEN_MINIMO 11
static void rehash(HashQTable *hashtable,unsigned int nuevaLen);
static unsigned int siguientePrimo(unsigned int n);


int fn_hashQ(HashQTable hashtable,int key)
{
	return key % hashtable.len;
}

int fn_rehashQ(HashQTable hashtable,int index,int k)
{
	return (index+k*k) % hashtable.len;	
}

int fn_insertKey(HashQTable *hashtable,void *data)
{
	int index,n_index,k=0,key;
	key = hashtable->folding(data);
	index = fn_hashQ(*hashtable,key);
	
	if( hashtable->table[index] == NULL || hashtable->table[index]==hashtable )
	{
		hashtable->table[index] = data;
		hashtable->cant++;
		if(hashtable->verbose)printf("\n K: %d",k);
		return 1;
	}
	else
	{
		k = 1;
		n_index = fn_rehashQ(*hashtable,index,k);
		
		while(hashtable->table[n_index] != NULL && hashtable->table[n_index] != hashtable && k < hashtable->len)
		{			
			k += 1;
			n_index = fn_rehashQ(*hashtable,index,k);
			
		}		
		if( k >= hashtable->len )
		{
			rehash(hashtable,siguientePrimo(hashtable->len*2));
			return fn_insertKey(hashtable,data);
		}
		hashtable->table[n_index] = data;
		hashtable->cant++;
		if(hashtable->verbose)printf("\n K: %d",k);
		return 1;		
	}	
}


void* fn_searchKey(HashQTable *hashtable,void *data)
{	
	int index,n_index,k=0,key;
	key = hashtable->folding(data);
	index = fn_hashQ(*hashtable,key);
	
	if(hashtable->table[index]==NULL)
		return NULL;
	void *dataTable = hashtable->table[index];
	
	if( hashtable!=dataTable && hashtable->comparar(dataTable,data) == 0 )
	{	
		if(hashtable->verbose)printf("\n K: %d",k);
		return dataTable;	
	}
	
	else
	{
		k = 1;
		n_index = fn_rehashQ(*hashtable,index,k);
		dataTable = hashtable->table[n_index];
		
		while(dataTable != NULL && k < hashtable->len)
		{
			if( hashtable!=dataTable &&  hashtable->comparar(dataTable,data) == 0)
			{
				if(hashtable->verbose)printf("\n K: %d",k);
				return dataTable;	
			}			
			k += 1;
			n_index = fn_rehashQ(*hashtable,index,k);
			dataTable = hashtable->table[n_index];		
		}
		if(hashtable->verbose)printf("\n K: %d",k);
		return NULL;
	}
}


void* fn_deleteKey(HashQTable *hashtable,void *data)
{	
	int index,n_index,k=0,key;
	key = hashtable->folding(data);
	index = fn_hashQ(*hashtable,key);
	
	if(hashtable->table[index]==NULL)
		return NULL;
	void *dataTable = hashtable->table[index];
	
	if( hashtable!=dataTable && hashtable->comparar(dataTable,data) == 0 )
	{	
		if(hashtable->verbose)printf("\n K: %d",k);			
		hashtable->table[index] = hashtable;
		hashtable->cant--;
		return dataTable;
	}
	
	else
	{
		k = 1;
		n_index = fn_rehashQ(*hashtable,index,k);
		dataTable = hashtable->table[n_index];
		
		while(dataTable != NULL && k < hashtable->len)
		{			
			if(dataTable != hashtable && hashtable->comparar(dataTable,data) == 0)
			{
				if(hashtable->verbose)printf("\n K: %d",k);
				hashtable->table[n_index] = hashtable;
				hashtable->cant--;
				return dataTable;	
			}			
			k += 1;
			n_index = fn_rehashQ(*hashtable,index,k);
			dataTable = hashtable->table[n_index];		
		}
		return NULL;
	}
}



static int esPrimo(unsigned int n)
{
	if(n < 2) return 0;
	for(unsigned int i = 2; i*i <= n; i++)
		if(n % i == 0) return 0;
	return 1;
}

//Con longitud prima el sondeo cuadratico recorre (len+1)/2 posiciones distintas
static unsigned int siguientePrimo(unsigned int n)
{
	while(!esPrimo(n)) n++;
	return n;
}

static void rehash(HashQTable *hashtable,unsigned int nuevaLen)
{
	void *dataTable;
	void **oldTable = hashtable->table;
	unsigned int oldLen = hashtable->len;
	int verbose = hashtable->verbose;
	hashtable->len = nuevaLen;
	hashtable->cant = 0;
	hashtable->verbose = 0;
	hashtable->table = calloc( hashtable->len ,sizeof(void*));
	for(unsigned int i = 0; i < oldLen ; i++)
	{
		dataTable = oldTable[i];
		if( dataTable!=hashtable && dataTable!=NULL)
			fn_insertKey(hashtable,dataTable);
	}
	hashtable->verbose = verbose;
	free(oldTable);
}

void remap(HashQTable *hashtable)
{
	float factor = (float)hashtable->cant * 100 / hashtable->len;
	if( factor > hashtable->max || (factor < hashtable->min && hashtable->len > LEN_MINIMO) )
	{
		unsigned int nuevaLen = siguientePrimo( hashtable->cant * 100 / hashtable->fixed + 1 );
		if( nuevaLen < LEN_MINIMO )
			nuevaLen = LEN_MINIMO;
		if( nuevaLen != hashtable->len )
			rehash(hashtable,nuevaLen);
	}
}


//Visita TODAS las coincidencias (claves repetidas: autor, fecha, inicial)
int fn_searchAll(HashQTable *hashtable,void *data,fn_visitar visitar,void *contexto)
{
	int index,n_index,encontrados = 0;
	index = fn_hashQ(*hashtable,hashtable->folding(data));
	for(unsigned int k = 0; k < hashtable->len; k++)
	{
		n_index = fn_rehashQ(*hashtable,index,k);
		void *dataTable = hashtable->table[n_index];
		if(dataTable == NULL)
			break;
		if( dataTable != hashtable && hashtable->comparar(dataTable,data) == 0 )
		{
			visitar(dataTable,contexto);
			encontrados++;
		}
	}
	return encontrados;
}

//Elimina exactamente ese dato (comparando direcciones), sirve con claves repetidas
int fn_deleteExact(HashQTable *hashtable,void *data)
{
	int index,n_index;
	index = fn_hashQ(*hashtable,hashtable->folding(data));
	for(unsigned int k = 0; k < hashtable->len; k++)
	{
		n_index = fn_rehashQ(*hashtable,index,k);
		void *dataTable = hashtable->table[n_index];
		if(dataTable == NULL)
			break;
		if( dataTable == data )
		{
			hashtable->table[n_index] = hashtable;
			hashtable->cant--;
			return 1;
		}
	}
	return 0;
}
