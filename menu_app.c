#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define MAX_ITEMS   100
#define MAX_LINE    256
#define MAX_ID      32
#define MAX_NAME    64

#define CSV_INPUT   "practice-data.csv"
#define CSV_OUTPUT  "inventory_saved.csv"

typedef struct {
    char item_id[MAX_ID];
    char name[MAX_NAME];
    int quantity;
    int unit_price_cents;
    int stock;
} Item;

static void safe_copy(char *dest, size_t dest_size, const char *src) {
    if (dest_size == 0) return;
    strncpy(dest, src, dest_size - 1);
    dest[dest_size - 1] = '\0';
}

static void format_dollars(long long cents, char *buf, size_t buf_size) {
    long long abs_cents = (cents < 0) ? -cents : cents;
    if (cents < 0) {
        snprintf(buf, buf_size, "-$%lld.%02lld", abs_cents / 100, abs_cents % 100);
    } else {
        snprintf(buf, buf_size, "$%lld.%02lld", abs_cents / 100, abs_cents % 100);
    }
}

/* Strip trailing newline and whitespace */
static void trim_line(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r' || s[len - 1] == ' ' || s[len - 1] == '\t')) {
        s[--len] = '\0';
    }
}

/* Strict positive integer parser: rejects empty, letters, decimals, negative, zero, overflow */
static int parse_positive_int(const char *str, int *out_val) {
    char *endptr = NULL;
    long val;

    if (!str || *str == '\0') return 0;

    /* Skip leading spaces only */
    while (*str == ' ' || *str == '\t') str++;
    if (*str == '\0') return 0;

    /* Reject signs like '+' or '-' explicitly for strict quantity validation */
    if (*str == '-' || *str == '+') return 0;

    val = strtol(str, &endptr, 10);

    /* Reject if any non-digit trailing chars (e.g., "12abc", "3.5") */
    while (*endptr == ' ' || *endptr == '\t') endptr++;
    if (*endptr != '\0') return 0;

    /* Reject zero or overflow */
    if (val <= 0 || val > INT_MAX) return 0;

    *out_val = (int)val;
    return 1;
}

/* Load CSV into bounded array */
int load_from_csv(const char *filename, Item items[], int max_items) {
    FILE *fp = fopen(filename, "r");
    char line[MAX_LINE];
    int count = 0;

    if (!fp) {
        printf("[ERROR] Cannot open input file: %s\n", filename);
        return -1;
    }

    if (!fgets(line, sizeof(line), fp)) {
        printf("[VALIDATION] Input file '%s' is empty.\n", filename);
        fclose(fp);
        return 0;
    }

    while (fgets(line, sizeof(line), fp)) {
        char *tok_id, *tok_name, *tok_qty, *tok_price, *tok_stock;
        Item *it;

        trim_line(line);
        if (strlen(line) == 0) continue;

        if (count >= max_items) {
            printf("[WARN] Buffer limit (%d) reached.\n", max_items);
            break;
        }

        tok_id    = strtok(line, ",");
        tok_name  = strtok(NULL, ",");
        tok_qty   = strtok(NULL, ",");
        tok_price = strtok(NULL, ",");
        tok_stock = strtok(NULL, ",");

        if (!tok_id || !tok_name || !tok_qty || !tok_price || !tok_stock) {
            printf("[WARN] Skipping malformed CSV row.\n");
            continue;
        }

        it = &items[count];
        memset(it, 0, sizeof(Item));
        safe_copy(it->item_id, sizeof(it->item_id), tok_id);
        safe_copy(it->name, sizeof(it->name), tok_name);
        it->quantity = atoi(tok_qty);
        it->unit_price_cents = atoi(tok_price);
        it->stock = atoi(tok_stock);
        count++;
    }

    fclose(fp);
    return count;
}

/* Save updated inventory back to CSV */
int save_to_csv(const char *filename, const Item items[], int count) {
    FILE *fp = fopen(filename, "w");
    int i;

    if (!fp) {
        printf("[ERROR] Could not open '%s' for writing.\n", filename);
        return -1;
    }

    fprintf(fp, "item_id,name,quantity,unit_price,stock\n");
    for (i = 0; i < count; i++) {
        fprintf(fp, "%s,%s,%d,%d,%d\n",
                items[i].item_id,
                items[i].name,
                items[i].quantity,
                items[i].unit_price_cents,
                items[i].stock);
    }

    if (fclose(fp) != 0) {
        printf("[ERROR] Failed to close '%s'.\n", filename);
        return -1;
    }
    return 0;
}

void display_inventory(const Item items[], int count) {
    int i;
    long long total_all = 0;
    long long total_ok = 0;
    int ok_count = 0, flagged_count = 0;
    char buf_all[32], buf_ok[32];

    if (count <= 0) {
        printf("[INFO] No inventory records loaded.\n");
        return;
    }

    printf("\n%-10s | %-10s | %3s | %8s | %5s | %10s | %s\n",
           "ITEM_ID", "NAME", "QTY", "PRICE(c)", "STOCK", "LINE(c)", "STATUS");
    printf("-------------------------------------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        long long line_cents = (long long)items[i].quantity * (long long)items[i].unit_price_cents;
        total_all += line_cents;

        if (items[i].quantity > items[i].stock) {
            printf("%-10s | %-10s | %3d | %8d | %5d | %10lld | INSUFFICIENT_STOCK\n",
                   items[i].item_id, items[i].name, items[i].quantity,
                   items[i].unit_price_cents, items[i].stock, line_cents);
            flagged_count++;
        } else {
            printf("%-10s | %-10s | %3d | %8d | %5d | %10lld | OK\n",
                   items[i].item_id, items[i].name, items[i].quantity,
                   items[i].unit_price_cents, items[i].stock, line_cents);
            total_ok += line_cents;
            ok_count++;
        }
    }

    format_dollars(total_all, buf_all, sizeof(buf_all));
    format_dollars(total_ok, buf_ok, sizeof(buf_ok));
    printf("-------------------------------------------------------------------------------\n");
    printf("Records: %d | OK: %d | Insufficient Stock: %d\n", count, ok_count, flagged_count);
    printf("Grand Total (ALL rows) : %lld cents (%s)\n", total_all, buf_all);
    printf("Grand Total (OK only)  : %lld cents (%s)\n", total_ok, buf_ok);
}

void update_item_quantity(Item items[], int count) {
    char id_buf[MAX_LINE];
    char qty_buf[MAX_LINE];
    int i, found = -1, new_qty = 0;

    printf("Enter ITEM_ID (e.g., ITEM-0001): ");
    if (!fgets(id_buf, sizeof(id_buf), stdin)) return;
    trim_line(id_buf);

    for (i = 0; i < count; i++) {
        if (strcmp(items[i].item_id, id_buf) == 0) {
            found = i;
            break;
        }
    }

    if (found < 0) {
        printf("[ERROR] Item '%s' not found.\n", id_buf);
        return;
    }

    printf("Selected %s (%s) | Current Qty: %d | Stock: %d\n",
           items[found].item_id, items[found].name, items[found].quantity, items[found].stock);
    printf("Enter new quantity (positive whole number): ");
    if (!fgets(qty_buf, sizeof(qty_buf), stdin)) return;
    trim_line(qty_buf);

    if (!parse_positive_int(qty_buf, &new_qty)) {
        printf("[REJECTED] Malformed quantity '%s'. Must be a positive integer (no letters, decimals, zero, or negative).\n", qty_buf);
        return;
    }

    if (new_qty > items[found].stock) {
        printf("[WARN] Requested quantity (%d) exceeds available stock (%d).\n", new_qty, items[found].stock);
    }

    items[found].quantity = new_qty;
    printf("[UPDATED] %s quantity set to %d.\n", items[found].item_id, new_qty);
}

int main(int argc, char *argv[]) {
    const char *input_file = (argc > 1) ? argv[1] : CSV_INPUT;
    Item items[MAX_ITEMS];
    char choice_buf[MAX_LINE];
    int choice = 0;
    int count = 0;

    printf("=== Inventory Billing CLI - Menu & Validation (Task 3) ===\n");
    count = load_from_csv(input_file, items, MAX_ITEMS);
    if (count < 0) {
        printf("[RESULT] Continuing with 0 records. Place '%s' in the same folder.\n", input_file);
        count = 0;
    } else {
        printf("[LOADED] %d records from '%s'.\n", count, input_file);
    }

    while (1) {
        printf("\n----------- MAIN MENU -----------\n");
        printf("1. View Inventory & Invoice Totals\n");
        printf("2. Update Item Quantity (Strict Validation)\n");
        printf("3. Save Inventory to '%s'\n", CSV_OUTPUT);
        printf("4. Exit\n");
        printf("Select an option (1-4): ");

        if (!fgets(choice_buf, sizeof(choice_buf), stdin)) {
            printf("\n[INFO] Input stream closed. Exiting.\n");
            break;
        }
        trim_line(choice_buf);

        if (!parse_positive_int(choice_buf, &choice) || choice < 1 || choice > 4) {
            printf("[REJECTED] Invalid menu option '%s'. Please enter 1, 2, 3, or 4.\n", choice_buf);
            continue;
        }

        if (choice == 1) {
            display_inventory(items, count);
        } else if (choice == 2) {
            update_item_quantity(items, count);
        } else if (choice == 3) {
            if (save_to_csv(CSV_OUTPUT, items, count) == 0) {
                printf("[SAVED] %d records persisted to '%s'.\n", count, CSV_OUTPUT);
            }
        } else if (choice == 4) {
            printf("Exiting Inventory Billing CLI. Goodbye!\n");
            break;
        }
    }

    return 0;
}
