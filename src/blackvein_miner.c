/*
 * BLACK VEIN - MINER
 * A tiny console demo inspired by the voxel mining game "Black Vein: Quarantine".
 * AI-assisted C project: deterministic world generation, turn-based mining,
 * resource management and two module upgrades. Standard C, no third-party libs.
 */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH      12
#define DEPTH      24
#define CORE_DEPTH 20
#define LINE_LEN   128

typedef enum {
    CELL_STONE = 0,
    CELL_COAL,
    CELL_IRON,
    CELL_GOLD,
    CELL_CRYSTAL,
    CELL_CORE
} CellType;

typedef struct {
    int  grid[DEPTH][WIDTH];
    int  depth;              /* player stands above grid[depth] */
    int  x;
    int  energy;
    int  max_energy;
    int  drill;              /* 0..3 */
    int  battery;            /* 0..2 */
    int  coal, iron, gold, crystal;
    int  over;
    int  won;
} Game;

static const char *cell_name(int t)
{
    switch (t) {
    case CELL_COAL:    return "coal";
    case CELL_IRON:    return "iron";
    case CELL_GOLD:    return "gold";
    case CELL_CRYSTAL: return "energy crystal";
    case CELL_CORE:    return "source core";
    default:           return "stone";
    }
}

static char cell_symbol(int t)
{
    switch (t) {
    case CELL_COAL:    return 'c';
    case CELL_IRON:    return 'i';
    case CELL_GOLD:    return 'g';
    case CELL_CRYSTAL: return '*';
    case CELL_CORE:    return '@';
    default:           return '.';
    }
}

/* Deterministic pseudo-random ore layout: same world every run. */
static int ore_seed(int d, int x)
{
    return (d * 73 + x * 151 + 2041) % 97;
}

static void init_game(Game *g)
{
    int d, x;

    for (d = 0; d < DEPTH; d++) {
        for (x = 0; x < WIDTH; x++) {
            int r = ore_seed(d, x);
            int t = CELL_STONE;

            if (d == CORE_DEPTH && (x == 5 || x == 6)) {
                t = CELL_CORE;
            } else if (d > 0 && d % 5 == 0 && x == (d * 3) % WIDTH) {
                t = CELL_CRYSTAL;
            } else if (d > 0 && d % 4 == 0 && x == (d * 5 + 1) % WIDTH) {
                t = CELL_GOLD;
            } else if (r < 18) {
                t = CELL_COAL;
            } else if (r < 35) {
                t = CELL_IRON;
            }
            g->grid[d][x] = t;
        }
    }

    g->depth = 0;
    g->x = 5;
    g->energy = 100;
    g->max_energy = 100;
    g->drill = 0;
    g->battery = 0;
    g->coal = g->iron = g->gold = g->crystal = 0;
    g->over = 0;
    g->won = 0;
}

static int dig_cost(const Game *g)
{
    int cost = 10 - g->drill * 3;
    return cost < 3 ? 3 : cost;
}

static void print_banner(void)
{
    printf("BLACK VEIN - MINER (C console demo)\n");
    printf("Dig down to depth %d and cut the source core before energy runs out.\n", CORE_DEPTH);
    printf("Type 'help' for commands.\n");
}

static void print_help(void)
{
    printf("Commands:\n");
    printf("  dig        mine the cell directly below you and descend one level\n");
    printf("  look       show the next five layers\n");
    printf("  status     show depth, energy and modules\n");
    printf("  bag        show collected resources\n");
    printf("  move N     move to column N (0..%d), costs 2 energy\n", WIDTH - 1);
    printf("  recharge   spend one energy crystal to restore 60 energy\n");
    printf("  upgrade drill    spend 3 iron + 2 gold: lower dig cost\n");
    printf("  upgrade battery  spend 2 crystal + 3 gold: raise max energy\n");
    printf("  quit       exit the game\n");
}

static void print_status(const Game *g)
{
    printf("Depth %d/%d, column %d | Energy %d/%d | Drill LV%d | Battery LV%d\n",
           g->depth, CORE_DEPTH, g->x, g->energy, g->max_energy,
           g->drill, g->battery);
}

static void print_bag(const Game *g)
{
    printf("Bag: coal=%d iron=%d gold=%d crystal=%d\n",
           g->coal, g->iron, g->gold, g->crystal);
}

static void print_columns(void)
{
    int x;
    printf("   ");
    for (x = 0; x < WIDTH; x++) {
        printf("%c", (x % 10) + '0');
    }
    printf("\n");
}

static void show_look(const Game *g)
{
    int d, x, end;

    print_columns();
    end = g->depth + 5;
    if (end > DEPTH) end = DEPTH;
    for (d = g->depth; d < end; d++) {
        printf("%2d ", d);
        for (x = 0; x < WIDTH; x++) {
            if (d == g->depth && x == g->x) {
                printf("P");
            } else {
                printf("%c", cell_symbol(g->grid[d][x]));
            }
        }
        printf("\n");
    }
    printf("P=player c=coal i=iron g=gold *=crystal @=core\n");
}

static void do_dig(Game *g)
{
    int cell;
    int cost;

    if (g->depth >= DEPTH) {
        printf("You reached the bottom. Nothing left to dig.\n");
        return;
    }

    cost = dig_cost(g);
    if (g->energy < cost) {
        printf("Not enough energy (need %d, have %d). Use 'recharge'.\n", cost, g->energy);
        g->over = 1;
        return;
    }
    g->energy -= cost;

    cell = g->grid[g->depth][g->x];
    printf("Dug %s at depth %d. Energy -%d -> %d.\n",
           cell_name(cell), g->depth, cost, g->energy);

    switch (cell) {
    case CELL_COAL:    g->coal++;    break;
    case CELL_IRON:    g->iron++;    break;
    case CELL_GOLD:    g->gold++;    break;
    case CELL_CRYSTAL: g->crystal++; break;
    case CELL_CORE:
        g->won = 1;
        g->over = 1;
        printf("Source core cut. ARC-7 signal stable. YOU WIN.\n");
        return;
    default:
        break;
    }

    g->depth++;
    if (g->depth >= DEPTH) {
        g->over = 1;
        printf("You reached the bottom without finding the core.\n");
    }
}

static void do_recharge(Game *g)
{
    int amount;

    if (g->crystal <= 0) {
        printf("No energy crystal in storage.\n");
        return;
    }
    g->crystal--;
    amount = g->max_energy - g->energy;
    if (amount > 60) amount = 60;
    g->energy += amount;
    printf("Crystal consumed. Energy +%d -> %d/%d.\n", amount, g->energy, g->max_energy);
}

static void do_move(Game *g, const char *arg)
{
    int x;

    if (sscanf(arg, "%d", &x) != 1 || x < 0 || x >= WIDTH) {
        printf("Usage: move 0..%d\n", WIDTH - 1);
        return;
    }
    if (g->energy < 2) {
        printf("Not enough energy to move.\n");
        g->over = 1;
        return;
    }
    g->energy -= 2;
    g->x = x;
    printf("Moved to column %d. Energy -2 -> %d.\n", x, g->energy);
}

static void do_upgrade(Game *g, const char *module)
{
    if (strcmp(module, "drill") == 0) {
        if (g->drill >= 3) {
            printf("Drill already at max level.\n");
        } else if (g->iron < 3 || g->gold < 2) {
            printf("Need 3 iron + 2 gold.\n");
        } else {
            g->iron -= 3;
            g->gold -= 2;
            g->drill++;
            printf("Drill upgraded to LV%d. Dig cost is now %d.\n", g->drill, dig_cost(g));
        }
    } else if (strcmp(module, "battery") == 0) {
        if (g->battery >= 2) {
            printf("Battery already at max level.\n");
        } else if (g->crystal < 2 || g->gold < 3) {
            printf("Need 2 crystal + 3 gold.\n");
        } else {
            g->crystal -= 2;
            g->gold -= 3;
            g->battery++;
            g->max_energy = 100 + g->battery * 30;
            g->energy = g->max_energy;
            printf("Battery upgraded to LV%d. Max energy is now %d.\n",
                   g->battery, g->max_energy);
        }
    } else {
        printf("Unknown module: %s (use drill or battery).\n", module);
    }
}

int main(void)
{
    Game g;
    char line[LINE_LEN];
    char *cmd;

    init_game(&g);
    print_banner();

    while (!g.over) {
        printf("\n> ");
        if (fgets(line, sizeof(line), stdin) == NULL) break;
        line[strcspn(line, "\r\n")] = '\0';

        cmd = strtok(line, " ");
        if (cmd == NULL) continue;

        if (strcmp(cmd, "dig") == 0) {
            do_dig(&g);
        } else if (strcmp(cmd, "look") == 0) {
            show_look(&g);
        } else if (strcmp(cmd, "status") == 0) {
            print_status(&g);
        } else if (strcmp(cmd, "bag") == 0) {
            print_bag(&g);
        } else if (strcmp(cmd, "recharge") == 0) {
            do_recharge(&g);
        } else if (strcmp(cmd, "move") == 0) {
            char *arg = strtok(NULL, " ");
            if (arg == NULL) {
                printf("Usage: move 0..%d\n", WIDTH - 1);
            } else {
                do_move(&g, arg);
            }
        } else if (strcmp(cmd, "upgrade") == 0) {
            char *module = strtok(NULL, " ");
            if (module == NULL) {
                printf("Usage: upgrade drill|battery\n");
            } else {
                do_upgrade(&g, module);
            }
        } else if (strcmp(cmd, "help") == 0) {
            print_help();
        } else if (strcmp(cmd, "quit") == 0) {
            printf("Signal interrupted. Bye.\n");
            break;
        } else {
            printf("Unknown command: %s. Type 'help'.\n", cmd);
        }
    }

    if (g.won) {
        printf("Final score: %d\n", 2000 + g.depth * 5 + g.coal * 10 +
               g.iron * 15 + g.gold * 25 + g.crystal * 40);
    }
    return 0;
}
