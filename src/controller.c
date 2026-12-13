#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int countLines(FILE *f)
{
    /* save position */
    unsigned pos = ftell(f);

    int numLines = 0;
    int c;

    /* move to top of file */
    rewind(f);

    do
    {
        c = fgetc(f);
        if (c == '\n')
            numLines++;
    } while (c != EOF);

    /* return to saved position */
    fseek(f, pos, SEEK_SET);

    return numLines;
}

typedef struct
{
    int vertex;
    int numEdges;
    int capacity;
    int *edges;
} GraphElement;

#define concat(a, b) a##b
#define concat2(a, b) concat(a, b)
#define GS1 concat2(var1, __LINE__)
#define GS2 concat2(var2, __LINE__)

/* iterate by edge. */
#define each_edge(edge, ge)                  \
    GraphElement GS1 = (ge);                 \
    if (GS1.numEdges > 0)                    \
        for (int GS2 = 0, edge = *GS1.edges; \
             GS2 < GS1.numEdges;             \
             GS2++, edge = GS1.edges[GS2])

typedef struct
{
    int numElements;
    int capacity;
    GraphElement *elements;
} Graph;

/* iterate by vertex. vertex must be a pre-existing graph element. */
#define each_vertex(vertex, g)                                       \
    Graph GS1 = (g);                                                 \
    vertex = GS1.numElements > 0 ? *GS1.elements : (GraphElement){}; \
    if (GS1.numElements > 0)                                         \
        for (int GS2 = 0;                                            \
             GS2 < GS1.numElements;                                  \
             GS2++, vertex = GS1.elements[GS2])

/* create a new graph */
#define INIT_GRAPH_CAP 10
#define NEW_GRAPH \
    (Graph) { 0, INIT_GRAPH_CAP, malloc(sizeof(GraphElement) * INIT_GRAPH_CAP) }

GraphElement *findVertex(Graph g, int v)
{
    int i = 0;
    for (; i < g.numElements; i++)
    {
        if (g.elements[i].vertex == v)
            return g.elements + i;
    }

    return NULL;
}

/* return 1 if the graph has a given vertex otherwise 0 */
int vertexP(Graph g, int vertex)
{
    return findVertex(g, vertex) != NULL;
}

/* add a vertex with no edges to a graph. MUTATES
   undefined behavior for NULL g, undefined if vertex already present. */
void addVertex(Graph *g, int vertex)
{
    const int INITIAL_CAPACITY = 10;
    /* extend array if needed */
    if (g->numElements == g->capacity)
    {
        g->capacity *= 2;
        g->elements = realloc(g->elements, g->capacity * sizeof(GraphElement));
    }

    /* add new element */
    g->elements[g->numElements] = (GraphElement){
        .vertex = vertex,
        .numEdges = 0,
        .capacity = INITIAL_CAPACITY,
        .edges = malloc(sizeof(int) * INITIAL_CAPACITY)};

    g->numElements++;
}

/* add an edge to a vertex in a graph. MUTATES
   undefined behavior for vertex missing.*/
void addEdge(Graph g, int vertex, int edge)
{
    GraphElement *v = findVertex(g, vertex);

    if (v->numEdges == v->capacity)
    {
        v->capacity *= 2;
        v->edges = realloc(v->edges, v->capacity * sizeof(int));
    }

    /* add new element */
    v->edges[v->numEdges] = edge;
    v->numEdges++;
}

/* remove unused data from previous runs in the files */
void clearChannels()
{
    for (int i = 0; i <= 9; i++)
    {
        char input[255];
        sprintf(input, "channels/input_%d", i);
        FILE *in = fopen(input, "w");
        fclose(in);

        char output[255];
        sprintf(output, "channels/output_%d", i);
        FILE *out = fopen(output, "w");
        fclose(out);
    }
}

/* this repeats a block of code a fixed number of times. */
#define repeat(t)  \
    int GS1 = (t); \
    for (int GS2 = 0; GS2 < GS1; GS2++)

/* this creates a loop that runs once every second up to the specified duration*/
#define timed_loop(duration) \
    int GS1 = (duration);    \
    for (int GS2 = 0; GS2 < GS1; sleep(1), GS2++)

int main(int argc, char *argv[])
{
    clearChannels();

    Graph g = NEW_GRAPH;
    // set up the graph
    {
        FILE *topology = fopen("resources/topology.txt", "r");
        int numLines = countLines(topology);

        repeat(numLines)
        {
            int from, to;
            fscanf(topology, "%d %d", &from, &to);
            if (!vertexP(g, from))
                addVertex(&g, from);
            addEdge(g, from, to);
        }

        fclose(topology);
    }

    // get the number of seconds
    const int DEFAULT_DUR = 10;
    int duration = DEFAULT_DUR;
    if (argc > 1)
        sscanf(argv[1], "%d", &duration);

    // main work loop for the controller.
    // read output files, if there's new messages, send them to the correct places.
    long inputPositions[10] = (long[10]){0};
    timed_loop(duration)
    {
        FILE *outputFiles[10];

        // open the output files
        GraphElement n;
        each_vertex(n, g)
        {
            char fname[255];
            sprintf(fname, "channels/input_%d", n.vertex);
            outputFiles[n.vertex] = fopen(fname, "a");
        }

        // for each input file
        each_vertex(n, g)
        {
            int node = n.vertex;

            // open the file and go to where we last stopped
            FILE *inputFile;
            {
                char fname[255];
                sprintf(fname, "channels/output_%d", node);
                inputFile = fopen(fname, "r");
            }

            if (inputPositions[node] != 0)
                fseek(inputFile, inputPositions[node], SEEK_SET);

            // stream the data out to all those files
            for (int c = fgetc(inputFile); c != EOF; c = fgetc(inputFile))
            {
                each_edge(edge, n)
                    fputc(c, outputFiles[edge]);
            }

            // update the input position and clsoe the file
            inputPositions[node] = ftell(inputFile);
            fclose(inputFile);
        }

        // close the output files
        each_vertex(n, g)
            fclose(outputFiles[n.vertex]);
    }
}
