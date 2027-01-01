#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int d[N];
void add(int l, int r)
{
    d[l]++;
    d[r + 1]--;
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        scanf("%d%d", &a, &b);
        if (a > b)
            swap(a, b);
        add(a + 1, b + k);
        add(a + b, a + b);
    }
    int s = 0, best = -1, pos = 0;
    for (int i = 2; i <= 2 * k; ++i)
    {
        s += d[i];
        if (s > best)
        {
            best = s;
            pos = i;
        }
    }
    cout << 2 * n - best << " " << pos;
}
