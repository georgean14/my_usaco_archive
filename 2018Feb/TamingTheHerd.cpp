#include <bits/stdc++.h>

using namespace std;

int main() {
	freopen("taming.in", "r", stdin);
	freopen("taming.out", "w", stdout);
	int n;
	cin >> n;
	vector<int> entry(n);
	for (int i = 0; i < n; i++) { cin >> entry[i]; }

	vector<vector<int>> range_ans(n, vector<int>(n));
	for (int i = 0; i < n; i++) {
		for (int j = i; j < n; j++) {
			if (j) {
				range_ans[i][j] = range_ans[i][j - 1] + (entry[j] == j - i ? 0 : 1);
			} else {
				range_ans[i][j] = (entry[j] == j - i ? 0 : 1);
			}
		}
	}

	vector<vector<int>> dp(n + 1, vector<int>(n, INT32_MAX));
	for (int i = 1; i <= n; i++) {
		for (int j = i - 1; j < n; j++) {
			if (!j) {
				if (entry[j] == 0) {
					dp[i][j] = 0;
				} else {
					dp[i][j] = 1;
				}
				continue;
			}

			// Case 1
			if (dp[i][j - 1] != INT32_MAX) { dp[i][j] = dp[i][j - 1] + 1; }

			// Case 2
			if (entry[j] && dp[i - 1][j - 1] != INT32_MAX) {
				dp[i][j] = min(dp[i][j], dp[i - 1][j - 1] + 1);
			}

			// Case 3
			if (j - entry[j] - 1 >= 0 && dp[i - 1][j - entry[j] - 1] != INT32_MAX) {
				dp[i][j] = min(dp[i][j], dp[i - 1][j - entry[j] - 1] +
				                             range_ans[j - entry[j]][j]);
			}
			if (j - entry[j] == 0 && i == 1) {
				dp[i][j] = min(dp[i][j], range_ans[j - entry[j]][j]);
			}
		}
	}

	for (int i = 1; i <= n; i++) { cout << dp[i][n - 1] << endl; }
}