# Agritech Company Database

> A fully normalized **relational database** for an agricultural-technology company — outlets, customers,
> products (crops & fertilizers), orders, deliveries, warehouses, and multi-currency payments.
> **Solo** technical work (teammates handled the presentation) · MySQL.

## Design highlights
- **15 normalized tables** (master, transaction, junction) with clean referential integrity.
- **REGEX `CHECK` constraints** validating all ID formats (e.g. `^CI[0-9]{3}$`).
- **Supertype/subtype pattern:** `MsProduct` → `MsCrop` / `MsFertilizer`.
- **Multi-currency** payments via a `CurrencyRate` lookup with IDR conversion.
- Proper `ON DELETE`/`ON UPDATE` actions (CASCADE / RESTRICT) per relationship semantics.

```mermaid
erDiagram
    MsProduct ||--o| MsCrop : "subtype"
    MsProduct ||--o| MsFertilizer : "subtype"
    MsCustomer ||--o{ MsOrder : places
    MsOrder ||--|{ OrderDetail : contains
    MsOrder ||--o{ MsDelivery : fulfilled_by
    MsPayment ||--o{ OrderPaymentAllocation : allocates
```

Proudest: **normalization rigor**. Would improve: stored procedures/triggers/views + a small CRUD app on top.

## Files
- `schema_create_insert.sql` — DDL + seed data
- `scenario_queries.sql` — analytical/business queries
- `ERD.png` — entity-relationship diagram
- `normalization.xlsx` — normalization analysis (1NF → 3NF)
- `presentation.pdf` — project presentation

> The full course report is kept out of this public repo because it lists several classmates' student
> IDs; it's available privately on request.

## Run
```sql
SOURCE schema_create_insert.sql;
SOURCE scenario_queries.sql;
```
`MySQL` · 15 tables · normalization + constraints
