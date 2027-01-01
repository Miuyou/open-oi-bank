#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
char a[N], b[N];
void read(char *s, int n)
{
    for (int i = 0; i < n; ++i)
    {
        int x;
        cin >> x;
        s[i] = x ? 'a' + x - 1 : 0;
    }
    s[n] = 0;
}
int main()
{
    int n;
    cin >> n;
    read(a, n);
    read(b, n);
    int c = strcmp(a, b);
    cout << strlen(a) << " " << strlen(b) << " " << ((c > 0) - (c < 0));
}
