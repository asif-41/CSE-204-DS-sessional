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
	rear = (rear + 1) % queueMaxSize ;  // circular queue implementation
	length-- ;
	return item ;
}


Queue::~Queue()
{
    if(data) delete[] data; //deallocate memory
    data = 0; //set to NULL
}

//****************Queue class ends here************************


//******************Graph class starts here**************************
class Graph
{
	int nVertices, nEdges ;
	bool directed ;
	int **matrix, *parent, *color, *dist ; //adjacency matrix to store the graph
	//define other variables required for bfs such as color, parent, and dist
	//you must use pointers and dynamic allocation

public:
	Graph(bool dir = false);
	~Graph();
	void setnVertices(int n);
	void addEdge(int u, int v);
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
	matrix = 0 ;
	directed = dir ;
	parent = 0;
	color = 0;
	dist = 0;
	//set direction of the graph
	//define other variables to be initialized
}

void Graph::setnVertices(int n)
{
	this->nVertices = n ;

	//allocate space for the matrix
    matrix = new int*[nVertices];
    for(int i=0;i<nVertices;i++)
    {
        matrix[i] = new int[nVertices];
        for(int j=0;j<nVertices;j++)
            matrix[i][j] = 0; //initialize the matrix cells to 0
    }
    parent = new int[nVertices];
	color = new int[nVertices];
	dist = new int[nVertices];
}

void Graph::addEdge(int u, int v)
{
    //write your code here
    if(u<0 || u>=nVertices || v<0 || v>=nVertices) return;
    matrix[u][v] = 1;
    if(!directed) matrix[v][u] = 1;

}

void Graph::removeEdge(int u, int v)
{
    //write this function
    if(u<0 || u>=nVertices || v<0 || v>=nVertices) return;
    matrix[u][v]=0;
    if(!directed) matrix[v][u]=0;
}

bool Graph::isEdge(int u, int v)
{
    //returns true if (u,v) is an edge, otherwise should return false
    if(u<0 || u>=nVertices || v<0 || v>=nVertices) return false;

    if(matrix[u][v] || matrix[v][u]) return true;
    else return false;
}

int Graph::getDegree(int u,bool out)
{
    //returns the degree of vertex u
    if(u<0 || u>=nVertices) return -1;
    int ret=0;
    if(!directed || out) {
        for(int i=0; i<nVertices; i++) {
            if(matrix[u][i]) ret++;
        }
    }
    else {
        for(int i=0; i<nVertices; i++) {
            if(matrix[i][u]) ret++;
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
    for(int i=0; i<nVertices; i++) {
        if(matrix[u][i]) printf(" %d",i);
    }
    printf("\n");
}

bool Graph::hasCommonAdjacent(int u, int v)
{
    //returns true if vertices u and v have common adjacent vertices
    if(u<0 || u>=nVertices || v<0 || v>=nVertices) return false;
    for(int i=0; i<nVertices; i++) {
        if(matrix[u][i] && matrix[v][i]) return true;
    }
    return false;
}

void Graph::bfs(int source)
{
    //write this function
    if(source<0 || source>=nVertices) return;

    for(int i=0; i<nVertices; i++) {
        color[i]=WHITE;
        parent[i]=-1;
        dist[i]=-1;
    }
    color[source]=GREY;
    parent[source]=-2;
    dist[source]=0;

    Queue bleh;
    bleh.enqueue(source);

    int idx;

    while(!bleh.empty()) {
        idx=bleh.dequeue();
        for(int i=0; i<nVertices; i++) {
            if(matrix[idx][i] != 1 || color[i]!=WHITE) continue;

            color[i]=GREY;
            parent[i]=idx;
            dist[i]=dist[idx]+1;
            bleh.enqueue(i);
        }
        color[idx]=BLACK;
    }
/*
    printf("source: %d\n",source);
    printf("color:\n");
    for(int i=0; i<nVertices; i++) {
        if(color[i]!=-1) printf("node %d color %d\n",i,color[i]);
    }
    printf("distance from %d:\n",source);
    for(int i=0; i<nVertices; i++) {
        if(dist[i]!=-1) printf("%d-->%d distance %d\n",source,i,dist[i]);
    }
    printf("parent:\n");
    for(int i=0; i<nVertices; i++) {
        printf("node %d parent %d\n",i,parent[i]);
    }
    */
}

int Graph::getDist(int u, int v)
{
    //returns the shortest path distance from u to v
    //must call bfs using u as the source vertex, then use distance array to find the distance
    if(u<0 || u>=nVertices || v<0 || v>=nVertices) return INFINITY;

    bfs(u);
    if(dist[v]==-1) return INFINITY;
    else return dist[v];
}

void Graph::printGraph()
{
    printf("\nNumber of vertices: %d, Number of edges: %d\n", nVertices, nEdges);
    for(int i=0;i<nVertices;i++)
    {
        printf("%d:", i);
        for(int j=0; j<nVertices;j++)
        {
            if(matrix[i][j]==1)
                printf(" %d", j);
        }
        printf("\n");
    }
}

Graph::~Graph()
{
    //write your destructor here
    //printf("Destructing\n");
    delete[] parent;
    delete[] color;
    delete[] dist;
    for(int i=0; i<nVertices; i++) delete[] matrix[i];
    delete[] matrix;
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
            int u, v;
            scanf("%d %d", &u, &v);
            g.addEdge(u, v);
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
