#include <bits/stdc++.h>
using namespace std;
long long x;

long long record(int d)
{
    x += d;
    return x;
}
void room(int local, int d)
{
    cout << record(d) << ' ' << local << '\n';
}
int main()
{
    int n;
    cin >> n >> x;
    for (int i = 1; i <= n; ++i)
    {
        int v, d;
        cin >> v >> d;
        room(v, d);
    }
}
