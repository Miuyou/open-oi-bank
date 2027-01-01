#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, x, m;
    cin >> n >> x >> m;
    long long v = 0;
    for (int i = n; i >= 0; --i)
    {
        int a;
        scanf("%d", &a);
        v = (v * x + a) % m;
    }
    cout << (v + m) % m;
}
