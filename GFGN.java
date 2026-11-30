import java.util.ArrayList;
class GFGN {
    static int isSafe(int[][] mat, int row, int col) {
        int n = mat.length;
        int i, j;
        for (i = 0; i < row; i++)
            if (mat[i][col] == 1)
                return 0;
        for (i = row - 1, j = col - 1;
             i >= 0 && j >= 0; i--, j--)
            if (mat[i][j] == 1)
                return 0;
        for (i = row - 1, j = col + 1;
             j < n && i >= 0; i--, j++)
            if (mat[i][j] == 1)
                return 0;
        return 1;
    }
    static void placeQueens(int row, int[][] mat,
            ArrayList<ArrayList<Integer>> result) {
        int n = mat.length;
        if (row == n) {
            ArrayList<Integer> ans = new ArrayList<>();
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    if (mat[i][j] == 1) {
                        ans.add(j + 1);
                    }
                }
            }
            result.add(ans);
            return;
        }
        for (int i = 0; i < n; i++) {
            if (isSafe(mat, row, i) == 1) {
                mat[row][i] = 1;
                placeQueens(row + 1, mat, result);
                mat[row][i] = 0;
            }
        }
    }
    static ArrayList<ArrayList<Integer>> nQueen(int n) {
        int[][] mat = new int[n][n];
        ArrayList<ArrayList<Integer>> result =
                new ArrayList<>();
        placeQueens(0, mat, result);
        return result;
    }
    public static void main(String[] args) {
        int n = 4;
        ArrayList<ArrayList<Integer>> result = nQueen(n);
        for (ArrayList<Integer> ans : result) {
            for (int i : ans) {
                System.out.print(i + " ");
            }
            System.out.println();
        }
    }
}
