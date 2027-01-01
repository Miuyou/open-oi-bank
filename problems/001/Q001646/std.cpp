#include <bits/stdc++.h>
using namespace std;
int a[200010], b[200010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &b[i]);
    sort(a + 1, a + n + 1);
    sort(b + 1, b + n + 1);
    int t = 0;
    for (int i = 1; i <= n; ++i)
        if (a[i] > b[t + 1])
            ++t;
    cout << t;
}
