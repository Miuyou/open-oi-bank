#include <bits/stdc++.h>
using namespace std;
char s[200005], *firstPos[200005];

char *locate(int k)
{
    return firstPos[k];
}
int main()
{
    int n, q;
    cin >> n >> q >> s;
    char *p = s;
    while (*p)
    {
        if (*p == 'X')
        {
            ++p;
            continue;
        }
        char *l = p;
        while (*p == '.')
            ++p;
        int d = p - l;
        if (!firstPos[d])
            firstPos[d] = l;
    }
    for (int k = n - 1; k >= 1; --k)
    {
        char *v = firstPos[k + 1];
        if (v && (!firstPos[k] || v < firstPos[k]))
            firstPos[k] = v;
    }
    while (q--)
    {
        int k;
        cin >> k;
        char *pos = locate(k);
        if (pos)
            cout << pos - s + 1 << '\n';
        else
            cout << "0\n";
    }
}
