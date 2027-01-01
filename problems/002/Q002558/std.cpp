#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int h[N], a[N];
int main()
{
    int n, top = 0;
    cin >> n;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &h[i]);
        if (h[i] == -1)
        {
            top = 0;
            continue;
        }
        while (top && h[i] > h[a[top]])
        {
            int j = a[top--];
            if (!top)
                break;
            int p = a[top];
            ans += 1LL * (i - p - 1) * (min(h[p], h[i]) - h[j]);
        }
        a[++top] = i;
    }
    cout << ans;
}
