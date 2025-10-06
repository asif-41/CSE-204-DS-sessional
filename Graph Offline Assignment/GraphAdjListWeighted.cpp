#include<stdio.h>
#include<stdlib.h>
#define NULL_VALUE -999999
#define INFINITY 999999
#define WHITE 1
#define GREY 2
#define BLACK 3

class Queue
{
    int queueInitSize ;
    int queueMaxSize;
    int * data;
    int length;
    int front;
    int rear;
public:
    Queue();
    ~Queue();
    void enqueue(int item); //insert item in the queue
    int dequeue(); //returns the item according to FIFO
    bool empty(); //return true if Queue is empty
};

Queue::Queue()
{
    queueInitSize = 2 ;
    queueMaxSize = queueInitSize;
    data = new int[queueMaxSize] ; //allocate initial memory
    length = 0 ;
    front = 0;
    rear = 0;
}


void Queue::enqueue(int item)
{
	if (length == queueMaxSize)
	{
		int * tempData ;
		//allocate new memory space for tempList
		queueMaxSize = 2 * queueMaxSize ;
		tempData = new int[queueMaxSize] ;
		int i, j;
		j = 0;
		for( i = rear; i < length ; i++ )
		{
			tempData[j++] = data[i] ; //copy items from rear
		}
		for( i = 0; i < rear ; i++ )
		{
			tempData[j++] = data[i] ; //copy items before rear
		}
		rear = 0 ;
		front = length ;
		delete[] data ; //free the memory allocated before
		data = tempData ; //make list to point to new memory
	}

	data[front] = item ; //store new item
	front = (front + 1) % queueMaxSize ;
	length++ ;
}


bool Queue::empty()
{
	if(length == 0) return true ;
	else return false ;
}


int Queue::dequeue()
{
	if(length == 0) return NULL_VALUE ;
	int item = data[rear] ;
	rear = (rear + 1) % queueMaxSize ;   // circular queue implementation
	length-- ;
	return item ;
}


Queue::~Queue()
{
    if(data) delete[] data; //deallocate memory
    data = 0; //set to NULL
}

//****************Queue class ends here************************

//****************Dynamic ArrayList class based************************
class ArrayList
{
	int * list;
	int length ;
	int listMaxSize ;
	int listInitSize ;
public:
	ArrayList() ;
	~ArrayList() ;
	int searchItem(int item) ;
    void insertItem(int item) ;
	void removeItem(int item) ;
	void removeItemAt(int item);
	int getItem(int position) ;
	int getLength();
	bool empty();
	void printList();
} ;


ArrayList::ArrayList()
{
	listInitSize = 2 ;
	listMaxSize = listInitSize ;
	list = new int[listMaxSize] ;
	length = 0 ;
}

void ArrayList::insertItem(int newitem)
{
	int * tempList ;
	if (length == listMaxSize)
	{
		//allocate new memory space for tempList
		listMaxSize = 2 * listMaxSize ;  // doubling memory when array is full
		tempList = new int[listMaxSize] ;
		int i;
        for( i = 0; i < length ; i++ )
        {
            tempList[i] = list[i] ; //copy all items from list to tempList
        }
        delete[] list ; //free the memory allocated before
        list = tempList ; //make list to point to new memory
	};

	list[length] = newitem ; //store new item
	length++ ;
}

int ArrayList::searchItem(int item)
{
	int i = 0;
	for (i = 0; i < length; i++)
	{
		if( list[i] == item ) return i;
	}
	return NULL_VALUE;
}

void ArrayList::removeItemAt(int position) //do not preserve order of items
{
	if ( position < 0 || position >= length ) return ; //nothing to remove
	list[position] = list[length-1] ;
	length-- ;
}


void ArrayList::removeItem(int item)
{
	int position;
	position = searchItem(item) ;
	if ( position == NULL_VALUE ) return ; //nothing to remove
	removeItemAt(position) ;
}


int ArrayList::getItem(int position)
{
	if(position < 0 || position >= length) return NULL_VALUE ;
	return list[position] ;
}

int ArrayList::getLength()
{
	return length ;
}

bool ArrayList::empty()
{
    if(length==0)return true;
    else return false;
}

void ArrayList::printList()
{
    int i;
    for(i=0;i<length;i++)
        printf("%d ", list[i]);
    printf("Current size: %d, current length: %d\n", listMaxSize, length);
}

ArrayList::~ArrayList()
{
    if(list) delete [] list;
    list = 0 ;
}

//******************ArrayList class ends here*************************

//******************Graph class starts here**************************
class Graph
{
	int nVertices, nEdges ;
	bool directed ;
	ArrayList  *adjList, *weightList, *parent, *color, *dist, *cost ;
	//define other variables required for bfs such as color, parent, and dist
	//you must use pointers and dynamic allocation

public:
	Graph(bool dir = false);
	~Graph();
	void setnVertices(int n);
	void addEdge(int u, int v,int w);
	void removeEdge(int u, int v);
	bool isEdge(int u, int v);
    int getDegree(int u,bool out=true);
    void printAdjVertices(int u);
    bool hasCommonAdjacent(int u, int v);
    int getDist(int u, int v);
    void printGraph();
	void bfs(int source); //will run bfs in the graph

};


Graph::Graph(bool dir)
{
	nVertices = 0 ;
	nEdges = 0 ;
	adjList = 0 ;
	weightList = 0;
	parent = 0 ;
	color = 0 ;
	dist = 0 ;
	cost = 0;
	directed = dir ; //set direction of the graph
	//define other variables to be initialized
}

void Graph::setnVertices(int n)
{
	this->nVertices = n ;
	if(adjList!=0) delete[] adjList ; //delete previous list
	adjList = new ArrayList[nVertices] ;
	if(weightList!=0) delete[] weightList ; //delete previous list
	weightList = new ArrayList[nVertices] ;
	parent = new ArrayList[nVertices] ;
	color = new ArrayList[nVertices] ;
	dist = new ArrayList[nVertices] ;
	cost = new ArrayList[nVertices] ;
}

void Graph::addEdge(int u, int v,int w)
{
    if(u<0 || v<0 || u>=nVertices || v>=nVertices) return; //vertex out of range
    this->nEdges++ ;
	adjList[u].insertItem(v) ;
	weightList[u].insertItem(w);
	if(!directed) {
        adjList[v].insertItem(u) ;
        weightList[v].insertItem(w) ;
	}
}

void Graph::removeEdge(int u, int v)
{
    //write this function
    if(u<0 || u>=nVertices || v<0 || v>=nVertices) return;

    int position = adjList[u].searchItem(v);

    if(position==NULL_VALUE) return;

    adjList[u].removeItemAt(position);
    weightList[u].removeItemAt(position);

    if(!directed) {
        position = adjList[v].searchItem(u);
        adjList[v].removeItemAt(position);
        weightList[v].removeItemAt(position);
    }
}

bool Graph::isEdge(int u, int v)
{
    //returns true if (u,v) is an edge, otherwise should return false
    if(u<0 || u>=nVertices || v<0 || v>=nVertices) return false;

    int k1,k2;

    k1=adjList[u].searchItem(v);
    k2=NULL_VALUE;
    if(directed) k2=adjList[v].searchItem(u);

    if(k1==NULL_VALUE && k2==NULL_VALUE) return false;
    else return true;
}

int Graph::getDegree(int u,bool out)
{
    //returns the degree of vertex u
    if(u<0 || u>=nVertices) return -1;
    int ret=0;
    if(!directed || out) ret=adjList[u].getLength();
    else {
        for(int i=0; i<nVertices; i++) {
            if(adjList[i].searchItem(u)!=NULL_VALUE) ret++;
        }
    }
    return ret;
}

void Graph::printAdjVertices(int u)
{
    //prints all adjacent vertices of a vertex u
    if(u<0 || u>=nVertices) {
        printf("Invalid vertex\n");
        return ;
    }

    printf("Adjacent nodes of node %d:",u);
    for(int i=0; i<adjList[u].getLength(); i++) printf("%d weight: %d\n",adjList[u].getItem(i),weightList[u].getItem(i));
    printf("\n");
}

bool Graph::hasCommonAdjacent(int u, int v)
{
    //returns true if vertices u and v have common adjacent vertices
    if(u<0 || u>=nVertices || v<0 || v>=nVertices) return false;
    for(int i=0; i<adjList[u].getLength(); i++) {
        for(int j=0; j<adjList[v].getLength(); j++) {
            if(adjList[u].getItem(i) == adjList[v].getItem(j)) return true;
        }
    }
    return false;
}

void Graph::bfs(int source)
{
    //write this function
    if(source<0 || source>=nVertices) return;

    for(int i=0; i<nVertices; i++) {
        if(color[i].getLength()==1) color[i].removeItemAt(0);
        if(parent[i].getLength()==1) parent[i].removeItemAt(0);
        if(dist[i].getLength()==1) dist[i].removeItemAt(0);
        if(cost[i].getLength()==1) cost[i].removeItemAt(0);
        color[i].insertItem(WHITE);
        parent[i].insertItem(-1);
    }
    color[source].removeItemAt(0);
    color[source].insertItem(GREY);
    parent[source].removeItemAt(0);
    parent[source].insertItem(-2);
    dist[source].insertItem(0);
    cost[source].insertItem(0);

    Queue bleh;
    bleh.enqueue(source);

    int idx,id;

    while(!bleh.empty()) {
        idx=bleh.dequeue();
        for(int i=0; i<adjList[idx].getLength(); i++) {
            id = adjList[idx].getItem(i);
            if(color[id].getItem(0)!=WHITE) continue;

            color[id].removeItemAt(0);
            color[id].insertItem(GREY);
            parent[id].removeItemAt(0);
            parent[id].insertItem(idx);
            dist[id].insertItem(dist[idx].getItem(0)+1);
            cost[id].insertItem(cost[idx].getItem(0)+weightList[idx].getItem(i));
            bleh.enqueue(id);
        }
        color[idx].removeItemAt(0);
        color[idx].insertItem(BLACK);
    }
/*
    printf("source: %d\n",source);
    printf("color:\n");
    for(int i=0; i<nVertices; i++) {
        printf("node %d color %d\n",i,color[i].getItem(0));
    }
    printf("distance from %d:\n",source);
    for(int i=0; i<nVertices; i++) {
        if(dist[i].getLength()!=0) printf("%d-->%d distance %d cost %d\n",source,i,dist[i].getItem(0),cost[i].getItem(0));
    }
    printf("parent:\n");
    for(int i=0; i<nVertices; i++) {
        printf("node %d parent %d\n",i,parent[i].getItem(0));
    }
*/
}

int Graph::getDist(int u, int v)
{
    //returns the shortest path distance from u to v
    //must call bfs using u as the source vertex, then use distance array to find the distance
    if(u<0 || u>=nVertices || v<0 || v>=nVertices) return INFINITY;

    bfs(u);
    if(dist[v].getLength()==0) return INFINITY;
    else return dist[v].getItem(0);
}

void Graph::printGraph()
{
    printf("\nNumber of vertices: %d, Number of edges: %d\n", nVertices, nEdges);
    for(int i=0;i<nVertices;i++)
    {
        printf("%d:\n", i);
        for(int j=0; j<adjList[i].getLength();j++)
        {
            printf("%d weight: %d\n", adjList[i].getItem(j),weightList[i].getItem(j));
        }
        printf("\n");
    }
}

Graph::~Graph()
{
    //write your destructor here
    delete[] adjList;
    delete[] weightList;
    delete[] parent;
    delete[] color;
    delete[] dist;
}


//**********************Graph class ends here******************************


//******main function to test your code*************************
int main(void)
{
    int n;
    int choice;
    bool dir;
    printf("Enter your choice:\n");
    printf("1. directed graph   2. undirected graph\n");
    scanf("%d",&choice);
    if(choice == 1)dir = true;
    else if(choice == 2)dir = false;

    Graph g(dir);
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    g.setnVertices(n);

    while(1)
    {
        printf("1. Add edge. \n");
        printf("2. Remove edge. \n");
        printf("3. Is edge. \n");
        printf("4. Degree. \n");
        printf("5. Adjacent vertices. \n");
        printf("6. Has Common Adjacent. \n");
        printf("7. BFS. \n");
        printf("8. Distance. \n");
        printf("9. Print Graph. \n");
        printf("10. Exit.\n\n");


        int ch;
        scanf("%d",&ch);
        if(ch==1)
        {
            int u, v, w;
            scanf("%d %d", &u, &v);
            printf("weight ");
            scanf("%d", &w);
            g.addEdge(u, v, w);
        }
        else if(ch==2)
        {
            int u, v;
            scanf("%d %d", &u, &v);
            g.removeEdge(u, v);
        }
        else if(ch==3)
        {
            int u, v;
            scanf("%d %d", &u, &v);
            if(g.isEdge(u,v)) printf("There is an edge between %d and %d\n",u,v);
            else printf("No edge between %d and %d\n",u,v);
        }
        else if(ch==4)
        {
            int u,v,k;
            scanf("%d", &u);

            if(dir) {
                printf("1.Out degree   2.In degree\n");
                scanf("%d",&v);
                if(v==1) k=g.getDegree(u,true);
                else k=g.getDegree(u,false);
            }
            else k=g.getDegree(u);

            if(k==-1) printf("Invalid vertex\n");
            else if(dir) {
                if(v) printf("Out degree of %d: %d\n",u,k);
                else printf("In degree of %d: %d\n",u,k);
            }
            else printf("Degree of %d: %d\n",u,k);
        }
        else if(ch==5)
        {
            int u;
            scanf("%d", &u);
            g.printAdjVertices(u);
        }
        else if(ch==6)
        {
            int u,v;
            scanf("%d %d", &u,&v);
            if(g.hasCommonAdjacent(u,v)) printf("%d and %d have common vertices\n",u,v);
            else printf("%d and %d do not have common vertices\n",u,v);
        }
        else if(ch==7)
        {
            int u;
            scanf("%d", &u);
            g.bfs(u);
        }
        else if(ch==8)
        {
            int u,v,k;
            scanf("%d %d", &u,&v);
            k=g.getDist(u,v);
            if(k==INFINITY) printf("There is no path between %d and %d\n",u,v);
            else printf("%d --> %d = %d\n",u,v,k);
        }
        else if(ch==9)
        {
            g.printGraph();
        }
        else if(ch==10)
        {
            break;
        }
        printf("\n");
    }
return 0;
}
