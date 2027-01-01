#include <bits/stdc++.h>
using namespace std;
int typeId[200005];
bool seen[200005];

int main()
{
    int n, m;
    cin >> n >> m;
    int cnt = 0, first = 0;
    for (int i = 1; i <= n; ++i)
    {
        char c;
        int x;
        cin >> c >> x;
        typeId[i] = c == 'B' ? x : typeId[x];
        int t = typeId[i];
        if (!seen[t])
        {
            seen[t] = true;
            ++cnt;
        }
        else if (!first)
            first = i;
    }
    cout << cnt << ' ' << first;
}
