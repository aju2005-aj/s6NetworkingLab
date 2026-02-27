#include <stdio.h>

#define MAX 20
#define INF 999

int cost[MAX][MAX];
int dist[MAX];
int visited[MAX];
int prev[MAX];
int num_routers, source;

void dijkstra();
void print_routing_table();
void print_path(int);

int main() {
    int i, j;

printf("LINK STATE ROUTING SIMULATION \n");

printf("Enter number of routers: ");
scanf("%d", &num_routers);

printf("Enter source router: ");
scanf("%d", &source);

printf("Enter cost matrix (Enter 999 for infinity):\n");
for(i = 0; i < num_routers; i++) {
for(j = 0; j < num_routers; j++) {
  scanf("%d", &cost[i][j]);
  }
  }

    dijkstra();
    print_routing_table();

    return 0;
}

void dijkstra() {
    int i, j, min, next;

    for(i = 0; i < num_routers; i++) {
        dist[i] = cost[source][i];
        visited[i] = 0;

        if(cost[source][i] != INF && i != source)
            prev[i] = source;
        else
            prev[i] = -1;
    }

    dist[source] = 0;
    visited[source] = 1;

    for(i = 1; i < num_routers; i++) {
        min = INF;
        next = -1;

        for(j = 0; j < num_routers; j++) {
            if(!visited[j] && dist[j] < min) {
                min = dist[j];
                next = j;
            }
        }

        if(next == -1)
            break;

        visited[next] = 1;

        for(j = 0; j < num_routers; j++) {
            if(!visited[j] && cost[next][j] != INF) {
                if(dist[next] + cost[next][j] < dist[j]) {
                    dist[j] = dist[next] + cost[next][j];
                    prev[j] = next;
                }
            }
        }
    }
}

void print_routing_table() {
    int i, next_hop;

    printf("\nROUTING TABLE FOR ROUTER %d\n", source);
    printf("Destination\tNextHop\tCost\tPath\n");

    for(i = 0; i < num_routers; i++) {

        if(i == source)
            continue;

        if(dist[i] == INF) {
            printf("%d\t\t-\tINF\tNo Path\n", i);
            continue;
        }

        next_hop = i;
        while(prev[next_hop] != source && prev[next_hop] != -1)
            next_hop = prev[next_hop];

        printf("%d\t\t%d\t%d\t", i, next_hop, dist[i]);
        print_path(i);
        printf("\n");
    }
}

void print_path(int node) {
    if(prev[node] == -1) {
        printf("%d", node);
        return;
    }

    print_path(prev[node]);
    printf("->%d", node);
}

