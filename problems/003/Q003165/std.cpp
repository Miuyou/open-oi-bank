#include <bits/stdc++.h>
using namespace std;
int last[1000010];
int main()
{
    int n, s = 0, l = 1, r;
    cin >> n;
    r = n + 1;
    fill(last, last + n, -1);
    last[0] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        s = (s + x) % n;
        if (last[s] >= 0 && i - last[s] < r - l + 1)
        {
            l = last[s] + 1;
            r = i;
        }
        last[s] = i;
    }
    cout << l << " " << r;
}
