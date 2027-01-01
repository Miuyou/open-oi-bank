#include <bits/stdc++.h>
using namespace std;
int p[500010];
int main()
{
    int n, k, d;
    cin >> n >> k >> d;
    for (int i = 1; i <= k; ++i)
        scanf("%d", &p[i]);
    int i = k;
    while (i > 0 && p[i] == n - 1LL * (k - i) * (d + 1))
        --i;
    if (!i)
    {
        cout << "-1\n";
        return 0;
    }
    ++p[i];
    for (int j = i + 1; j <= k; ++j)
        p[j] = p[j - 1] + d + 1;
    for (int j = 1; j <= k; ++j)
        printf("%d%c", p[j], j == k ? '\n' : ' ');
}
