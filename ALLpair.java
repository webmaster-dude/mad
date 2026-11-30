package allpair;
public class AllPair {
    public void pairs(int cost[][], int n) {
        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (cost[i][k] != Integer.MAX_VALUE &&
                        cost[k][j] != Integer.MAX_VALUE &&
                        cost[i][k] + cost[k][j] < cost[i][j]) {
                        cost[i][j] = cost[i][k] + cost[k][j];
                    }
                }
            }
        }
        System.out.println("All Pairs Shortest Path Matrix:");
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (cost[i][j] == Integer.MAX_VALUE)
                    System.out.print("INF\t");
                else
                    System.out.print(cost[i][j] + "\t");
            }
            System.out.println();
        }
    }
    public static void main(String[] args) {
        AllPair ap = new AllPair();
        int n = 4;
        int[][] cost = {
            {0, 5, Integer.MAX_VALUE, 10},
            {Integer.MAX_VALUE, 0, 3, Integer.MAX_VALUE},
            {Integer.MAX_VALUE, Integer.MAX_VALUE, 0, 1},
            {Integer.MAX_VALUE, Integer.MAX_VALUE, Integer.MAX_VALUE, 0}
        };
        ap.pairs(cost, n);
    }
}
