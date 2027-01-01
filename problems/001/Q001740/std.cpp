#include <bits/stdc++.h>
using namespace std;
const int N = 2000000 + 10;
int pos[N];
int main()
{
    int n;
    cin >> n;
    fill(pos, pos + 2 * n + 1, -1);
    int x = n, last = 0, l = 0, r = 0, best = 0;
    pos[x] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        scanf("%d", &a);
        if (a)
            last = i;
        if (a == 1)
            x++;
        if (a == 2)
            x--;
        if (pos[x] < 0)
            pos[x] = i;
        if (last > pos[x] && i - pos[x] > best)
        {
            best = i - pos[x];
            l = pos[x] + 1;
            r = i;
        }
    }
    cout << l << " " << r;
}
