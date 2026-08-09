#include <bits/stdc++.h>
using namespace std::chrono;
using namespace std;

const int n = 50;
vector<vector<int>> grid(50, vector<int>(50));
vector<vector<int>> tiles(50, vector<int>(50));
vector<int> xdir = {1, -1, 0, 0};
vector<int> ydir = {0, 0, 1, -1};

void mark(vector<vector<int>> &vis, int a, int b)
{
    vis[a][b] = 1;
    for (int i = 0; i < 4; i++)
    {
        int a1 = a + xdir[i];
        int b1 = b + ydir[i];
        if (a1 > -1 && a1 < 50 && b1 > -1 && b1 < 50 && tiles[a1][b1] == tiles[a][b])
        {
            vis[a1][b1] = 1;
        }
    }
}
int32_t main(int argc, char *argv[])
{
    // freopen(argv[1], "r", stdin);
    // freopen(argv[2],"w",stdout);
    auto start = high_resolution_clock::now();
    int s1, s2;
    cin >> s1 >> s2;

    for (int i = 0; i < 50; i++)
    {
        for (int j = 0; j < 50; j++)
        {
            cin >> tiles[i][j];
        }
    }
    for (int i = 0; i < 50; i++)
    {
        for (int j = 0; j < 50; j++)
        {
            cin >> grid[i][j];
        }
    }

    // we also calculate a path using a trivial greedy algorithm to compare our final solution of aco to
    vector<vector<int>> vis1(50, vector<int>(50));
    int greedy = 0;
    int x1 = s1;
    int x2 = s2;
    vector<pair<int, int>> gpath;
    while (1)
    {
        greedy += grid[x1][x2];
        gpath.emplace_back(x1, x2);
        mark(vis1, x1, x2);
        int most = -1;
        for (int j = 0; j < 4; j++)
        {
            int n1 = x1 + xdir[j];
            int n2 = x2 + ydir[j];
            if (n1 > -1 && n1 < 50 && n2 < 50 && n2 > -1 && vis1[n1][n2] == 0)
            {
                most = max(grid[n1][n2], most);
            }
        }
        if (most == -1)
        {
            break;
        }
        for (int j = 0; j < 4; j++)
        {
            int n1 = x1 + xdir[j];
            int n2 = x2 + ydir[j];
            if (n1 > -1 && n1 < 50 && n2 < 50 && n2 > -1 && vis1[n1][n2] == 0 && most == grid[n1][n2])
            {
                x1 = n1;
                x2 = n2;
                break;
            }
        }
    }

    const int m = 200; // number of ants
    const long long int a = 4;
    const long long int b = 3;

    // here i have declared evp as vector instead of a single int so that in the first few iterations,
    // i could use a higher value of evp to increase evaporation
    vector<double> evp = {1.0, 0.1};

    // tmax and tmin are the maximum and minimum permissible values of pheromones(Max-Min ACO)
    const int tmax = 10000;
    const int tmin = 500;

    vector<vector<double>> phr(50, vector<double>(50, 1));
    vector<pair<int, int>> bestpath;
    int bestscr = -1;
    int cntitr = 0;
    while (high_resolution_clock::now() - start < milliseconds(1900))
    {
        cntitr++;
        vector<vector<pair<int, int>>> path(m);
        vector<int> scr(m);
        for (int i = 0; i < m; i++)
        {
            int c1 = s1, c2 = s2;
            vector<vector<int>> vis(50, vector<int>(50, 0));

            while (1)
            {
                scr[i] += grid[c1][c2];
                path[i].emplace_back(c1, c2);
                mark(vis, c1, c2);

                vector<pair<double, int>> wgh;
                for (int j = 0; j < 4; j++)
                {
                    int f1 = c1 + xdir[j];
                    int f2 = c2 + ydir[j];
                    if (f1 > -1 && f1 < 50 && f2 > -1 && f2 < 50 && vis[f1][f2] == 0)
                    {

                        double weight = pow(phr[f1][f2], a) * pow(grid[f1][f2] + 1, b);
                        wgh.emplace_back(weight, j);
                    }
                }
                // if wgh is empty the path ends;
                if (wgh.empty())
                {
                    break;
                }

                double sum = 0;
                for (auto &[k, direct] : wgh)
                {
                    sum += k;
                }
                for (int j = 0; j < wgh.size(); j++)
                {
                    wgh[j].first /= sum;
                }

                // calculation of probability is done by generating a random number in [0,1)
                //  each possible move is given an interval in [0,1] equal to its probability
                //  if the randomly generated number lies in the range for a move, we choose that move
                random_device rd;
                uniform_real_distribution<> dis(0, 1);
                double num = dis(rd);
                sum = 0;
                int nextmove = 0;
                for (int j = 0; j < wgh.size(); j++)
                {
                    sum += wgh[j].first;
                    if (sum >= num)
                    {
                        nextmove = wgh[j].second;
                        break;
                    }
                }

                c1 += xdir[nextmove];
                c2 += ydir[nextmove];
            }
        }
        // the pheromones are updated according to the set of rules

        for (int i = 0; i < 50; i++)
        {
            for (int j = 0; j < 50; j++)
            {
                int idx = (cntitr > 300) ? 1 : 0;
                phr[i][j] *= (1 - evp[idx]);
            }
        }

        for (int i = 0; i < m; i++)
        {
            for (int j = 0; j < path[i].size(); j++)
            {

                phr[path[i][j].first][path[i][j].second] += scr[i];
            }
        }

        for (int i = 0; i < 50; i++)
        {
            for (int j = 0; j < 50; j++)
            {
                phr[i][j] = max(phr[i][j], double(tmin));
                phr[i][j] = min(phr[i][j], double(tmax));
            }
        }

        // find the best path of the run
        for (int i = 0; i < m; i++)
        {
            bestscr = max(bestscr, scr[i]);
        }
        for (int i = 0; i < m; i++)
        {
            if (scr[i] == bestscr)
            {
                bestpath = path[i];
                break;
            }
        }
    }
    // compare the answer with greedy
    if (greedy > bestscr)
    {
        bestpath = gpath;
    }

    for (int i = 1; i < bestpath.size(); i++)
    {
        if (bestpath[i].first == bestpath[i - 1].first + 1)
        {
            cout << "D";
        }
        else if (bestpath[i].first == bestpath[i - 1].first - 1)
        {
            cout << "U";
        }
        else if (bestpath[i].second == bestpath[i - 1].second - 1)
        {
            cout << "L";
        }
        else
        {
            cout << "R";
        }
    }

    return 0;
}