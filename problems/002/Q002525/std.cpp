#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, k;
    cin >> n >> k;
    if (k >= n || (k == 0 && n > 1))
    {
        cout << -1;
        return 0;
    }
    for (int i = 1; i <= n - k; ++i)
        printf("%d%c", i, i == n ? '\n' : ' ');
    int l = n - k + 1, r = n;
    for (int i = 1; i <= k; ++i)
    {
        int x = i % 2 ? r-- : l++;
        printf("%d%c", x, i == k ? '\n' : ' ');
    }
}
