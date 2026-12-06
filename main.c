
#include <stdio.h>

#define MAX 20

int adj[MAX][MAX];
int n;

// Initialize Graph
void initializeGraph()
{
    int i, j;

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            adj[i][j] = 0;
        }
    }
}

// Add Connection
void addConnection()
{
    int u, v;

    printf("Enter two computer numbers (0 to %d): ", n-1);
    scanf("%d %d", &u, &v);

    if(u < 0 || v < 0 || u >= n || v >= n)
    {
        printf("Invalid computer number!\n");
        return;
    }

    if(u == v)
    {
        printf("Self connection is not allowed!\n");
        return;
    }

    adj[u][v] = 1;
    adj[v][u] = 1;

    printf("Network connection added successfully!\n");
}

// Display Adjacency Matrix
void displayMatrix()
{
    int i, j;

    printf("\nAdjacency Matrix:\n\n");

    printf("   ");
    for(i = 0; i < n; i++)
        printf("%d ", i);

    printf("\n");

    for(i = 0; i < n; i++)
    {
        printf("%d  ", i);

        for(j = 0; j < n; j++)
        {
            printf("%d ", adj[i][j]);
        }

        printf("\n");
    }
}

// BFS Traversal
void BFS(int start)
{
    int visited[MAX] = {0};
    int queue[MAX];
    int front = 0, rear = -1;
    int current, i;

    if(start < 0 || start >= n)
    {
        printf("Invalid starting computer!\n");
        return;
    }

    visited[start] = 1;
    queue[++rear] = start;

    printf("\nBFS Traversal: ");

    while(front <= rear)
    {
        current = queue[front++];

        printf("%d ", current);

        for(i = 0; i < n; i++)
        {
            if(adj[current][i] == 1 && visited[i] == 0)
            {
                visited[i] = 1;
                queue[++rear] = i;
            }
        }
    }

    printf("\n");
}

// DFS Traversal
void DFSUtil(int vertex, int visited[])
{
    int i;

    visited[vertex] = 1;
    printf("%d ", vertex);

    for(i = 0; i < n; i++)
    {
        if(adj[vertex][i] == 1 && visited[i] == 0)
        {
            DFSUtil(i, visited);
        }
    }
}

void DFS(int start)
{
    int visited[MAX] = {0};

    if(start < 0 || start >= n)
    {
        printf("Invalid starting computer!\n");
        return;
    }

    printf("\nDFS Traversal: ");

    DFSUtil(start, visited);

    printf("\n");
}

// Check Network Connectivity
void checkConnectivity()
{
    int visited[MAX] = {0};
    int i, connected = 1;

    DFSUtil(0, visited);

    for(i = 0; i < n; i++)
    {
        if(visited[i] == 0)
        {
            connected = 0;
            break;
        }
    }

    if(connected)
        printf("\nNetwork is CONNECTED.\n");
    else
        printf("\nNetwork is NOT CONNECTED.\n");
}

// Main Function
int main()
{
    int choice, start;

    printf("========================================\n");
    printf(" COMPUTER NETWORK CONNECTIVITY ANALYZER\n");
    printf("========================================\n");

    printf("Enter number of computers (1-20): ");
    scanf("%d", &n);

    if(n < 1 || n > MAX)
    {
        printf("Invalid number of computers!\n");
        return 0;
    }

    initializeGraph();

    do
    {
        printf("\n========== MAIN MENU ==========\n");

        printf("1. Add Network Connection\n");
        printf("2. Display Adjacency Matrix\n");
        printf("3. BFS Traversal\n");
        printf("4. DFS Traversal\n");
        printf("5. Check Network Connectivity\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addConnection();
                break;

            case 2:
                displayMatrix();
                break;

            case 3:
                printf("Enter starting computer: ");
                scanf("%d", &start);
                BFS(start);
                break;

            case 4:
                printf("Enter starting computer: ");
                scanf("%d", &start);
                DFS(start);
                break;

            case 5:
                checkConnectivity();
                break;

            case 6:
                printf("\nThank you for using Network Analyzer!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while(choice != 6);

    return 0;
}
