#include <stdio.h>

struct router
{
    unsigned cost[20];
    unsigned from[20];
} routingTable[10];

int main()
{
    int costmat[20][20];
    int routers, i, j, k;
    int otherShorterPathExists;

    printf("Enter the number of routers: ");
    scanf("%d", &routers);

    printf("Enter the cost matrix:\n");

    /* Read cost matrix and initialize routing table */
    for(i = 0; i < routers; i++)
    {
        for(j = 0; j < routers; j++)
        {
            scanf("%d", &costmat[i][j]);

            if(i == j)
                costmat[i][j] = 0;

            routingTable[i].cost[j] = costmat[i][j];
            routingTable[i].from[j] = j;
        }
    }

    /* Distance Vector Algorithm */
    do
    {
        otherShorterPathExists = 0;

        for(i = 0; i < routers; i++)
        {
            for(j = 0; j < routers; j++)
            {
                for(k = 0; k < routers; k++)
                {
                    if(routingTable[i].cost[j] >
                       routingTable[i].cost[k] + routingTable[k].cost[j])
                    {
                        routingTable[i].cost[j] =
                        routingTable[i].cost[k] + routingTable[k].cost[j];

                        routingTable[i].from[j] = k;

                        otherShorterPathExists = 1;
                    }
                }
            }
        }

    } while(otherShorterPathExists);

    /* Print routing table */
    for(i = 0; i < routers; i++)
    {
        printf("\nRouting table for Router %d\n", i + 1);

        for(j = 0; j < routers; j++)
        {
            printf("Destination: Router %d  ",
                   j + 1);

            printf("Via: Router %d  ",
                   routingTable[i].from[j] + 1);

            printf("Distance: %d\n",
                   routingTable[i].cost[j]);
        }
    }

    return 0;
} 