#include <iostream>
using namespace std;

int main() {

    // Number of rows and columns
    int R, C;
    cin >> R >> C;

    // Original matrix
    int arr[100][100];

    // DP matrix
    long int dp[100][100];

    // Input matrix
    for(int i = 0; i < R; i++) {

        for(int j = 0; j < C; j++) {

            cin >> arr[i][j];

            // First row copied directly to DP
            if(i == 0) {
                dp[i][j] = arr[i][j];
            }
        }
    }

    // Process remaining rows
    for(int row = 1; row < R; row++) {

        long int firstMax = 0;
        long int secondMax = 0;

        // Find largest and second largest
        // value in previous DP row
        for(int col = 0; col < C; col++) {

            if(dp[row - 1][col] > firstMax) {

                secondMax = firstMax;
                firstMax = dp[row - 1][col];

            }
            else if(dp[row - 1][col] > secondMax) {

                secondMax = dp[row - 1][col];
            }
        }

        // Build current DP row
        for(int col = 0; col < C; col++) {

            // If current column contains
            // previous row's maximum
            if(dp[row - 1][col] == firstMax) {

                // Use second maximum
                dp[row][col] =
                    arr[row][col] + secondMax;
            }
            else {

                // Use first maximum
                dp[row][col] =
                    arr[row][col] + firstMax;
            }
        }
    }

    // Assume first value in last row is answer
    long int ans = dp[R - 1][0];

    // Find maximum in last DP row
    for(int col = 1; col < C; col++) {

        if(dp[R - 1][col] > ans) {

            ans = dp[R - 1][col];
        }
    }

    // Print answer
    cout << ans;

    return 0;
}
