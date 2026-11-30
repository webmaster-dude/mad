package dijkstraSSSP;
public class SSSP {
    public void shortestPaths(int cost[][], int v,
            int dist[], int S[], int n) {
        for (int i = 0; i < n; i++)
            dist[i] = cost[v][i];
        S[v] = 1;
        dist[v] = 0;
        for (int i = 1; i < n; i++) {
            int u = minDist(dist, S, n);
            if (u == -1)
                break;
            S[u] = 1;
            for (int w = 0; w < n; w++) {
                if (S[w] == 0 &&
                    cost[u][w] != Integer.MAX_VALUE &&
                    dist[u] != Integer.MAX_VALUE &&
                    dist[w] > dist[u] + cost[u][w]) {
                    dist[w] = dist[u] + cost[u][w];
                }
            }
        }
    }
    public int minDist(int dist[], int S[], int n) {
        int min = Integer.MAX_VALUE;
        int u = -1;
        for (int i = 0; i < n; i++) {
            if (S[i] == 0 && dist[i] < min) {
                min = dist[i];
                u = i;
            }
        }
        return u;
    }
    public void displayDist(int dist[], int n) {
        System.out.println("Shortest distances from source vertex 0:");
        for (int i = 0; i < n; i++) {
            System.out.println("Vertex " + i + " : " +
                (dist[i] == Integer.MAX_VALUE ? "INF" : dist[i]));
        }
    }
    public static void main(String args[]) {
        int cost[][] = {
            {0, 50, 45, 10, Integer.MAX_VALUE, Integer.MAX_VALUE},
            {Integer.MAX_VALUE, 0, 10, 15, Integer.MAX_VALUE, Integer.MAX_VALUE},
            {Integer.MAX_VALUE, Integer.MAX_VALUE, 0, Integer.MAX_VALUE, 30, Integer.MAX_VALUE},
            {20, Integer.MAX_VALUE, Integer.MAX_VALUE, 0, 15, Integer.MAX_VALUE},
            {Integer.MAX_VALUE, 20, 35, Integer.MAX_VALUE, 0, Integer.MAX_VALUE},
            {Integer.MAX_VALUE, Integer.MAX_VALUE, Integer.MAX_VALUE, Integer.MAX_VALUE, 3, 0}
        };
        int n = 6;
        int dist[] = new int[n];
        int S[] = new int[n];
        SSSP d = new SSSP();
        d.shortestPaths(cost, 0, dist, S, n);
        d.displayDist(dist, n);
    }
}
