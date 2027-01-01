#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
char p[N];
int last[N][26];
int main()
{
    cin >> (p + 1);
    int m = int(strlen(p + 1));
    for (int i = 1; i <= m; ++i)
    {
        for (int c = 0; c < 26; ++c)
            last[i][c] = last[i - 1][c];
        last[i][p[i] - 'a'] = i;
    }
    int q;
    cin >> q;
    while (q--)
    {
        int i;
        char c;
        cin >> i >> c;
        cout << i - last[i - 1][c - 'a'] << "\n";
    }
}
