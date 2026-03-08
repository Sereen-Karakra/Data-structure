/*
 Student Name: sereen karakra
 Student ID:1222377
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>  // For boolean type (true/false)
#include <time.h>     // For measuring execution time (clock_t, clock(), CLOCKS_PER_SEC)

// --- Constants ---
#define MAX_VERTICES 200        // Maximum number of cities/vertices in the graph
#define MAX_EDGES 1000          // Maximum number of possible edges
#define MAX_CITY_NAME_LENGTH 50 // Maximum length for a city name
#define INFINITY 999999         // A very large value to represent infinity (used in Prim's)

// --- Structures ---

// Represents an edge (road) in the graph
typedef struct Edge {
    int src;    // Source city ID
    int dest;   // Destination city ID
    int weight; // Weight/cost of the edge (distance)
} Edge;

// Represents a node in the adjacency list
typedef struct AdjNode {
    int dest;            // Destination city ID (neighbor)
    int weight;          // Weight of the edge to this neighbor
    struct AdjNode* next; // Pointer to the next node in the list
} AdjNode;

// Represents the entire graph using an adjacency list
typedef struct Graph {
    int num_vertices;    // Current number of vertices in the graph
    AdjNode** adj_lists; // Array of pointers to adjacency lists for each vertex
} Graph;

// Represents a node in the Min-Heap
typedef struct HeapNode {
    int vertex_id;
    int key_val; // Key value (weight) for this vertex
} HeapNode;


// --- Global Variables ---
char city_names[MAX_VERTICES][MAX_CITY_NAME_LENGTH]; // Stores city names
int num_cities = 0;                                  // Actual number of cities loaded

Edge all_edges[MAX_EDGES];       // Stores all edges from the input file
int num_total_edges = 0;         // Actual number of edges loaded

Graph* main_graph = NULL;        // Pointer to the main graph structure

// --- Global Variables for Disjoint Set Union (DSU) - Used by Kruskal's ---
int parent_kruskal[MAX_VERTICES]; // parent[i] stores the parent of element i
int ranks[MAX_VERTICES];          // ranks[i] stores the rank of the set rooted at i

// --- Global Variables for Prim's Algorithm ---
int key[MAX_VERTICES];          // Stores the minimum weight edge connecting to the MST
int parent_prim[MAX_VERTICES];  // Stores the parent of each vertex in the MST
bool inMST[MAX_VERTICES];       // True if vertex is included in MST

// --- Global Variables for Min-Heap (Used by Prim's with Heap) ---
HeapNode min_heap[MAX_VERTICES]; // Array to store heap elements
int heap_size = 0;               // Current size of the heap

// Stores the position of each vertex in the min_heap array
// pos_in_heap[vertex_id] = index in min_heap array
// Essential for the decrease_key operation
int pos_in_heap[MAX_VERTICES];


// --- Global Variables for Performance Tracking ---
double kruskal_last_time_ms; // Execution time for Kruskal's in milliseconds
int kruskal_last_cost;       // Total cost of Kruskal's MST

double prim_last_time_ms;    // Execution time for Prim's in milliseconds
int prim_last_cost;          // Total cost of Prim's MST


// --- Function Prototypes ---

// General Graph and Utility Functions
AdjNode* create_adj_node(int dest, int weight);
Graph* create_graph(int num_vertices_param);
void add_edge_to_graph(Graph* graph, int src, int dest, int weight);
int get_city_id(const char* city_name);
int get_existing_city_id(const char* city_name);
void printGraph();
void load_cities();
void free_graph(Graph* graph);

// DSU Functions (for Kruskal's Algorithm)
void make_set(int i);
int find_set(int i);
void union_sets(int i, int j);

// Kruskal's Algorithm Functions
int compareEdges(const void* a, const void* b); // Comparison function for sorting edges
void apply_kruskal_algorithm(); // Applies Kruskal's algorithm

// Min-Heap Functions (for Prim's with Heap)
void swap_heap_nodes(int idx1, int idx2);
void heapify_up(int idx);
void heapify_down(int idx);
void insert_heap(int vertex_id, int key_val);
HeapNode extract_min_heap();
void decrease_key_heap(int vertex_id, int new_key_val);

// Prim's Algorithm Functions (Modified to use Heap)
void apply_prim_algorithm(int start_vertex_id); // Applies Prim's algorithm

// Comparison Function
void compare_algorithms_performance(); // Compares the performance of both algorithms


// --- Main Function ---
int main() {
    int choice;
    char city_name_input[MAX_CITY_NAME_LENGTH];
    int start_city_id;

    // Initialize performance tracking variables
    kruskal_last_cost = 0;
    kruskal_last_time_ms = 0.0;
    prim_last_cost = 0;
    prim_last_time_ms = 0.0;

    do {
        printf("\n--- Main Menu ---\n");
        printf("1. Load cities (from cities.txt)\n");
        printf("2. Apply Prim's Algorithm\n");
        printf("3. Apply Kruskal's Algorithm\n");
        printf("4. Compare both algorithms\n");
        printf("5. Exit\n");
        printf("-------------------\n");
        printf("Enter your choice: ");

        // Read user choice and validate input
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number from the menu.\n");
            // Clear invalid input from the buffer
            while (getchar() != '\n');
            continue;
        }
        // Clear the newline character left by scanf
        while (getchar() != '\n');

        switch (choice) {
            case 1:
                load_cities();
                if (main_graph != NULL) {
                    printGraph(); // Display graph details after loading
                }
                break;
            case 2:
                if (num_cities == 0 || main_graph == NULL) {
                    printf("Please load cities first using option 1.\n");
                } else {
                    printf("Enter the starting city name for Prim's: ");
                    // Read city name, handling spaces
                    if (fgets(city_name_input, sizeof(city_name_input), stdin) == NULL) {
                        printf("Error reading city name.\n");
                        break;
                    }
                    // Remove trailing newline character
                    city_name_input[strcspn(city_name_input, "\n")] = 0;

                    start_city_id = get_existing_city_id(city_name_input);

                    if (start_city_id != -1) { // If city found
                        apply_prim_algorithm(start_city_id);
                    } else {
                        printf("City '%s' not found. Please enter an existing city name.\n", city_name_input);
                    }
                }
                break;
            case 3:
                if (num_cities == 0 || main_graph == NULL) {
                    printf("Please load cities first using option 1.\n");
                } else {
                    apply_kruskal_algorithm();
                }
                break;
            case 4:
                compare_algorithms_performance();
                break;
            case 5:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please select an option from 1 to 5.\n");
                break;
        }
    } while (choice != 5);

    // Free allocated graph memory before program ends
    if (main_graph != NULL) {
        free_graph(main_graph);
        main_graph = NULL;
    }

    return 0; // Indicate successful program termination
}


// --- Function Definitions ---

// Helper function to create a new adjacency list node
AdjNode* create_adj_node(int dest, int weight) {
    AdjNode* newNode = (AdjNode*)malloc(sizeof(AdjNode));
    if (newNode == NULL) {
        fprintf(stderr, "Memory allocation failed for adjacency node.\n");
        exit(EXIT_FAILURE); // Exit if memory allocation fails
    }
    newNode->dest = dest;
    newNode->weight = weight;
    newNode->next = NULL;
    return newNode;
}

// Function to create a new graph with a specified number of vertices
Graph* create_graph(int num_vertices_param) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    if (graph == NULL) {
        fprintf(stderr, "Memory allocation failed for graph structure.\n");
        exit(EXIT_FAILURE);
    }
    graph->num_vertices = num_vertices_param;
    graph->adj_lists = (AdjNode**)malloc(num_vertices_param * sizeof(AdjNode*));
    if (graph->adj_lists == NULL) {
        fprintf(stderr, "Memory allocation failed for adjacency lists.\n");
        free(graph); // Free graph structure if list allocation fails
        exit(EXIT_FAILURE);
    }
    int i;
    for (i = 0; i < num_vertices_param; i++) {
        graph->adj_lists[i] = NULL; // Initialize all adjacency lists as empty
    }
    return graph;
}

// Function to add an undirected edge between two vertices in the graph
void add_edge_to_graph(Graph* graph, int src, int dest, int weight) {
    // Add edge from source to destination
    AdjNode* newNode1 = create_adj_node(dest, weight);
    newNode1->next = graph->adj_lists[src];
    graph->adj_lists[src] = newNode1;

    // Add edge from destination to source (for undirected graph)
    AdjNode* newNode2 = create_adj_node(src, weight);
    newNode2->next = graph->adj_lists[dest];
    graph->adj_lists[dest] = newNode2;
}

// Function to get a city's ID from its name (adds new city if not found)
int get_city_id(const char* city_name) {
    int i;
    for (i = 0; i < num_cities; i++) {
        if (strcmp(city_names[i], city_name) == 0) {
            return i; // City found, return its ID
        }
    }
    // If city not found, add it
    if (num_cities < MAX_VERTICES) {
        strcpy(city_names[num_cities], city_name);
        return num_cities++; // Add city, return new ID, then increment count
    }
    fprintf(stderr, "Error: Maximum number of cities reached (%d). Cannot add more cities.\n", MAX_VERTICES);
    exit(EXIT_FAILURE); // Exit if max cities exceeded
}

// Function to get an existing city's ID, or -1 if not found
int get_existing_city_id(const char* city_name) {
    int i;
    for (i = 0; i < num_cities; i++) {
        if (strcmp(city_names[i], city_name) == 0) {
            return i;
        }
    }
    return -1; // City not found
}

// Function to print the graph's representation
void printGraph() {
    if (main_graph == NULL || num_cities == 0) {
        printf("Graph is empty or not loaded yet.\n");
        return;
    }
    printf("\n--- Graph Overview ---\n");
    printf("Total cities (Vertices): %d\n", num_cities);
    printf("Total roads (Edges): %d\n", num_total_edges);
    printf("------------------------\n");

    int v;
    for (v = 0; v < num_cities; v++) {
        printf("City %s (ID: %d):", city_names[v], v);
        AdjNode* current = main_graph->adj_lists[v];
        while (current) {
            printf(" -> connects to %s (%d km)", city_names[current->dest], current->weight);
            current = current->next;
        }
        printf("\n");
    }
    printf("------------------------\n");
}

// Function to load cities and roads from "cities.txt" and build the graph
void load_cities() {
    FILE* file = fopen("cities.txt", "r");
    if (file == NULL) {
        perror("Error opening cities.txt");
        printf("Please ensure 'cities.txt' is in the same directory as the executable.\n");
        return;
    }

    // Free previous graph data if it exists
    if (main_graph != NULL) {
        free_graph(main_graph);
        main_graph = NULL;
    }

    // Reset counters
    num_cities = 0;
    num_total_edges = 0;

    char line[256];
    printf("Loading cities and roads from cities.txt...\n");

    // First pass: Read all edges to identify all cities and their total count
    // This helps in allocating graph size correctly
    while (fgets(line, sizeof(line), file)) {
        char temp_line[256];
        strcpy(temp_line, line); // Copy line as strtok modifies the original string

        char* city1_name_ptr = strtok(temp_line, "#");
        char* city2_name_ptr = strtok(NULL, "#");
        char* weight_str_ptr = strtok(NULL, "#\n"); // Delimit by # or newline

        if (city1_name_ptr && city2_name_ptr && weight_str_ptr) {
            int weight = atoi(weight_str_ptr);

            // Get IDs for cities (and add if new)
            int city1_id = get_city_id(city1_name_ptr);
            int city2_id = get_city_id(city2_name_ptr);

            // Store the edge in the all_edges array for Kruskal's
            if (num_total_edges < MAX_EDGES) {
                all_edges[num_total_edges].src = city1_id;
                all_edges[num_total_edges].dest = city2_id;
                all_edges[num_total_edges].weight = weight;
                num_total_edges++;
            } else {
                fprintf(stderr, "Warning: Exceeded maximum allowed edges (%d). Some roads might be ignored.\n", MAX_EDGES);
                break; // Exit if max edges exceeded
            }
        }
    }

    fclose(file); // Close the file after the first pass

    // Create the graph structure after determining the final number of cities
    main_graph = create_graph(num_cities);

    // Second pass: Add all edges to the graph's adjacency list representation
    int i;
    for (i = 0; i < num_total_edges; i++) {
        add_edge_to_graph(main_graph,
                          all_edges[i].src,
                          all_edges[i].dest,
                          all_edges[i].weight);
    }

    printf("Successfully loaded %d cities and %d roads.\n", num_cities, num_total_edges);
}

// Function to free dynamically allocated graph memory
void free_graph(Graph* graph) {
    if (graph == NULL) return; // Do nothing if graph is null
    int i;
    for (i = 0; i < graph->num_vertices; i++) {
        AdjNode* current = graph->adj_lists[i];
        while (current) {
            AdjNode* temp = current;
            current = current->next;
            free(temp); // Free each node in the adjacency list
        }
    }
    free(graph->adj_lists); // Free the array of adjacency lists
    free(graph); // Free the graph structure itself
}


// --- DSU (Disjoint Set Union) Functions for Kruskal's Algorithm ---
// These functions are used to keep track of connected components in the graph

// Initializes a new set for an element
void make_set(int i) {
    parent_kruskal[i] = i; // Each element is its own parent initially
    ranks[i] = 0;          // Rank of the tree rooted at this element is zero
}

// Finds the representative (root) of the set containing an element, with path compression
int find_set(int i) {
    if (parent_kruskal[i] == i) {
        return i; // If element is its own parent, it's the root
    }
    // Path compression: make every node on the path point directly to the root
    return parent_kruskal[i] = find_set(parent_kruskal[i]);
}

// Merges two sets containing elements i and j, using union by rank
void union_sets(int i, int j) {
    int root_i = find_set(i); // Find root of i's set
    int root_j = find_set(j); // Find root of j's set

    if (root_i != root_j) { // If they are in different sets
        // Attach smaller rank tree under root of higher rank tree
        if (ranks[root_i] < ranks[root_j]) {
            parent_kruskal[root_i] = root_j;
        } else if (ranks[root_j] < ranks[root_i]) {
            parent_kruskal[root_j] = root_i;
        } else { // If ranks are equal, make one root and increment its rank
            parent_kruskal[root_j] = root_i;
            ranks[root_i]++;
        }
    }
}

// --- Kruskal's Algorithm Functions ---

// Custom comparison function for sorting edges by weight in ascending order
// Used by qsort
int compareEdges(const void* a, const void* b) {
    Edge* edgeA = (Edge*)a; // Cast pointer to Edge*
    Edge* edgeB = (Edge*)b; // Cast pointer to Edge*
    return edgeA->weight - edgeB->weight; // Compare weights
}

// Function to apply Kruskal's Algorithm to find the Minimum Spanning Tree (MST)
void apply_kruskal_algorithm() {
    printf("\nRunning Kruskal's Algorithm...\n");
    clock_t start_time = clock(); // Start time measurement

    // Initialize Disjoint Set Union structures for all cities
    int i;
    for (i = 0; i < num_cities; i++) {
        make_set(i);
    }

    // Sort all available edges by weight in ascending order
    qsort(all_edges, num_total_edges, sizeof(Edge), compareEdges);

    int edges_in_mst = 0;   // Count of edges added to the MST
    int mst_total_cost = 0; // Total cost of the MST

    printf("Constructed MST (Kruskal's Algorithm):\n");
    printf("----------------------------------\n");

    // Iterate through sorted edges
    for (i = 0; i < num_total_edges; i++) {
        Edge current_edge = all_edges[i];

        // Check if adding this edge forms a cycle (by checking if source and destination are already in the same set)
        if (find_set(current_edge.src) != find_set(current_edge.dest)) {
            mst_total_cost += current_edge.weight; // Add edge weight to total cost
            printf("  - %s <-> %s : %d km\n",
                   city_names[current_edge.src],
                   city_names[current_edge.dest],
                   current_edge.weight);

            union_sets(current_edge.src, current_edge.dest); // Merge the sets of the two vertices
            edges_in_mst++; // Increment edge count in MST

            // If V-1 edges are found, the MST is complete
            if (edges_in_mst == num_cities - 1) {
                break;
            }
        }
    }

    clock_t end_time = clock(); // End time measurement
    double time_taken_ms = ((double)(end_time - start_time)) / CLOCKS_PER_SEC * 1000.0;

    printf("----------------------------------\n");
    printf("Kruskal's MST Total Cost: %d km\n", mst_total_cost);
    printf("Kruskal's Execution Time: %.3f ms\n", time_taken_ms);

    // Store results for later comparison
    kruskal_last_cost = mst_total_cost;
    kruskal_last_time_ms = time_taken_ms;

    // Warning if not all cities could be connected (for disconnected graphs)
    if (num_cities > 1 && edges_in_mst != num_cities - 1) {
        printf("Warning: The graph might be disconnected. Not all cities could be connected by Kruskal's MST.\n");
    }
}

// --- Min-Heap Functions (Used by Prim's Algorithm) ---

// Helper function to swap two nodes in the heap array
void swap_heap_nodes(int idx1, int idx2) {
    HeapNode temp = min_heap[idx1];
    min_heap[idx1] = min_heap[idx2];
    min_heap[idx2] = temp;

    // Update the positions of the swapped vertices in pos_in_heap array
    pos_in_heap[min_heap[idx1].vertex_id] = idx1;
    pos_in_heap[min_heap[idx2].vertex_id] = idx2;
}

// Function to restore heap property by moving an element up
void heapify_up(int idx) {
    // While current node is not root and its key is smaller than its parent's, swap up
    while (idx > 0 && min_heap[idx].key_val < min_heap[(idx - 1) / 2].key_val) {
        swap_heap_nodes(idx, (idx - 1) / 2);
        idx = (idx - 1) / 2; // Move to parent's position
    }
}

// Function to restore heap property by moving an element down
void heapify_down(int idx) {
    int smallest = idx;
    int left_child = 2 * idx + 1;
    int right_child = 2 * idx + 2;

    // Find the smallest among current node and its children
    if (left_child < heap_size && min_heap[left_child].key_val < min_heap[smallest].key_val) {
        smallest = left_child;
    }
    if (right_child < heap_size && min_heap[right_child].key_val < min_heap[smallest].key_val) {
        smallest = right_child;
    }

    // If current node is not the smallest, swap with smallest and recursively heapify down
    if (smallest != idx) {
        swap_heap_nodes(idx, smallest);
        heapify_down(smallest);
    }
}

// Function to insert a new node into the heap
void insert_heap(int vertex_id, int key_val) {
    if (heap_size >= MAX_VERTICES) {
        fprintf(stderr, "Error: Heap is full. Cannot insert more elements.\n");
        return;
    }

    min_heap[heap_size].vertex_id = vertex_id;
    min_heap[heap_size].key_val = key_val;
    pos_in_heap[vertex_id] = heap_size; // Update vertex's position in heap
    heap_size++;
    heapify_up(heap_size - 1); // Restore heap property by moving up from new position
}

// Function to extract the node with the minimum key value (the root) from the heap
HeapNode extract_min_heap() {
    if (heap_size <= 0) {
        // If heap is empty, return a dummy node
        HeapNode dummy = {-1, INFINITY};
        return dummy;
    }

    HeapNode min_node = min_heap[0]; // Get the root node

    // Move the last element to the root
    heap_size--;
    if (heap_size > 0) {
        min_heap[0] = min_heap[heap_size];
        pos_in_heap[min_heap[0].vertex_id] = 0; // Update position of moved element
        heapify_down(0); // Restore heap property by moving down from the root
    }

    // Ensure the extracted node's position no longer points into the heap
    pos_in_heap[min_node.vertex_id] = -1;
    return min_node;
}

// Function to update (decrease) the key value of a specific vertex in the heap
void decrease_key_heap(int vertex_id, int new_key_val) {
    int idx = pos_in_heap[vertex_id]; // Get the current position of the vertex in the heap

    // Ensure the vertex is in the heap and has a valid position
    if (idx == -1 || idx >= heap_size) {
        return;
    }

    // If the new value is smaller than the current value, update it
    if (new_key_val < min_heap[idx].key_val) {
        min_heap[idx].key_val = new_key_val;
        heapify_up(idx); // Restore heap property by moving up from this updated position
    }
}

// --- Prim's Algorithm Functions (Modified to use Min-Heap) ---

// Function to apply Prim's Algorithm to find the Minimum Spanning Tree (MST)
void apply_prim_algorithm(int start_vertex_id) {
    printf("\nRunning Prim's Algorithm (starting from %s) with Min-Heap...\n", city_names[start_vertex_id]);
    clock_t start_time = clock(); // Start time measurement

    // Initialize all vertices
    int i;
    for (i = 0; i < num_cities; i++) {
        key[i] = INFINITY;      // Vertex key (min weight to connect to MST)
        inMST[i] = false;       // Track vertices added to MST
        parent_prim[i] = -1;    // Track parent in MST
        pos_in_heap[i] = -1;    // Initialize heap positions
    }

    // Set key of the starting vertex to 0 to make it the first picked
    key[start_vertex_id] = 0;

    // Initialize the heap: Add all vertices with their initial key values
    heap_size = 0; // Reset heap size for a clean start
    for(i = 0; i < num_cities; i++) {
        insert_heap(i, key[i]);
    }

    // Prim's continues as long as there are vertices in the heap
    while (heap_size > 0) {
        // Extract the vertex 'u' with the minimum key value from the heap
        HeapNode extracted_node = extract_min_heap();
        int u = extracted_node.vertex_id;

        // If the extracted node is dummy or has INFINITY key, it means remaining graph is disconnected
        if (u == -1 || extracted_node.key_val == INFINITY) {
             break;
        }

        inMST[u] = true; // Add the selected vertex 'u' to the MST

        // Iterate through all neighbors 'v' of vertex 'u'
        AdjNode* current_node = main_graph->adj_lists[u];
        while (current_node != NULL) {
            int v = current_node->dest;
            int weight = current_node->weight;

            // If 'v' is not yet in MST, and the edge (u, v) has less weight than current key[v],
            // and 'v' is still in the heap, update it.
            if (inMST[v] == false && weight < key[v] && pos_in_heap[v] != -1) {
                key[v] = weight;      // Update key of 'v'
                parent_prim[v] = u;   // Set 'u' as parent of 'v' in the MST
                decrease_key_heap(v, key[v]); // Update the key value in the heap
            }
            current_node = current_node->next;
        }
    }

    // Print the resulting Minimum Spanning Tree
    printf("Constructed MST (Prim's Algorithm):\n");
    printf("----------------------------------\n");
    int mst_total_cost = 0;
    int edges_in_mst = 0;

    // Collect edges forming the MST and calculate total cost
    for (i = 0; i < num_cities; i++) {
        if (parent_prim[i] != -1) { // If a vertex has a parent (not the starting vertex itself)
            printf("  - %s <-> %s : %d km\n",
                   city_names[parent_prim[i]],
                   city_names[i],
                   key[i]);
            mst_total_cost += key[i];
            edges_in_mst++;
        }
    }

    clock_t end_time = clock(); // End time measurement
    double time_taken_ms = ((double)(end_time - start_time)) / CLOCKS_PER_SEC * 1000.0;

    printf("----------------------------------\n");
    printf("Prim's MST Total Cost: %d km\n", mst_total_cost);
    printf("Prim's Execution Time: %.3f ms\n", time_taken_ms);

    // Store results for later comparison
    prim_last_cost = mst_total_cost;
    prim_last_time_ms = time_taken_ms;

    // Warning if not all cities could be connected (for disconnected graphs)
    if (num_cities > 1 && edges_in_mst != num_cities - 1) {
        printf("Warning: The graph might be disconnected. Not all cities could be connected by Prim's MST.\n");
    }
}

// --- Function to Compare Algorithm Performance ---
void compare_algorithms_performance() {
    // Check if algorithms have been run to gather data
    if (kruskal_last_cost == 0 && prim_last_cost == 0) {
        printf("\nNo run data available. Please run Kruskal's (Option 3) and Prim's (Option 2) first.\n");
        return;
    }
    printf("\n--- Algorithm Performance Comparison ---\n");
    printf("----------------------------------------\n");

    if (kruskal_last_cost != 0) {
        printf("Kruskal's Algorithm Last Run:\n");
        printf("  - Total MST Cost: %d km\n", kruskal_last_cost);
        printf("  - Execution Time: %.3f ms\n", kruskal_last_time_ms);
    } else {
        printf("Kruskal's Algorithm has not been run yet.\n");
    }

    printf("\n");

    if (prim_last_cost != 0) {
        printf("Prim's Algorithm Last Run:\n");
        printf("  - Total MST Cost: %d km\n", prim_last_cost);
        printf("  - Execution Time: %.3f ms\n", prim_last_time_ms);
    } else {
        printf("Prim's Algorithm has not been run yet.\n");
    }

    printf("\nComparison Summary:\n");
    if (kruskal_last_cost != 0 && prim_last_cost != 0) {
        if (kruskal_last_cost == prim_last_cost) {
            printf("  - Both algorithms resulted in the SAME Minimum Spanning Tree cost (%d km).\n", kruskal_last_cost);
        } else {
            printf("  - WARNING: MST costs are different! Kruskal's: %d km, Prim's: %d km. There might be an issue.\n", kruskal_last_cost, prim_last_cost);
        }

        if (kruskal_last_time_ms < prim_last_time_ms) {
            printf("  - Kruskal's was FASTER (%.3f ms) than Prim's (%.3f ms) for this run.\n", kruskal_last_time_ms, prim_last_time_ms);
        } else if (prim_last_time_ms < kruskal_last_time_ms) {
            printf("  - Prim's was FASTER (%.3f ms) than Kruskal's (%.3f ms) for this run.\n", prim_last_time_ms, kruskal_last_time_ms);
        } else {
            printf("  - Both algorithms had similar execution times (%.3f ms).\n", kruskal_last_time_ms);
        }
    } else {
        printf("  - Not enough data to compare. Please run both algorithms first.\n");
    }
    printf("----------------------------------------\n");
}
