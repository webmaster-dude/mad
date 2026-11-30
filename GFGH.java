import java.util.ArrayList;
import java.util.List;
public class GFGH {
    private static boolean isSafe(int vertex, int[][] adjMat,
            List<Integer> path, int pos) {
        if (adjMat[path.get(pos - 1)][vertex] == 0) {
            return false;
        }
        for (int i = 0; i < pos; i++) {
            if (path.get(i) == vertex) {
                return false;
            }
        }
        return true;
    }
    private static boolean hamCycleUtil(int[][] adjMat,
            List<Integer> path, int pos, int n) {
        if (pos == n) {
            return adjMat[path.get(pos - 1)][path.get(0)] == 1;
        }
        for (int v = 1; v < n; v++) {
            if (isSafe(v, adjMat, path, pos)) {
                path.set(pos, v);
                if (hamCycleUtil(adjMat, path, pos + 1, n)) {
                    return true;
                }
                path.set(pos, -1);
            }
        }
        return false;
    }
    public static List<Integer> hamCycle(int[][] adjMat) {
        int n = adjMat.length;
        List<Integer> path = new ArrayList<>(n);
        for (int i = 0; i < n; i++) {
            path.add(-1);
        }
        path.set(0, 0);
        if (!hamCycleUtil(adjMat, path, 1, n)) {
            List<Integer> noSolution = new ArrayList<>();
            noSolution.add(-1);
            return noSolution;
        }
        return path;
    }
    public static void main(String[] args) {
        int[][] adjMat = {
            {0, 1, 0, 1, 0},
            {1, 0, 1, 1, 1},
            {0, 1, 0, 0, 1},
            {1, 1, 0, 0, 1},
            {0, 1, 1, 1, 0}
        };
        List<Integer> path = hamCycle(adjMat);
        if (path.get(0) == -1) {
            System.out.println("Solution does not Exist");
        } else {
            for (int i = 0; i < path.size(); i++) {
                System.out.print(path.get(i) + " ");
            }
            System.out.print(path.get(0));
        }
    }
}
