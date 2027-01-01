#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    map<string, int> p;
    while (n--)
    {
        string s, t;
        cin >> s;
        t = s;
        if (p.count(s))
        {
            int &x = p[s];
            do
            {
                t = s + "#" + to_string(x++);
            } while (p.count(t));
        }
        p[t] = 1;
        cout << t << "\n";
    }
}
