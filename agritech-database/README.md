# Agritech Company Database

> A production-grade **relational database** for an agricultural-technology company — outlets, customers,
> products (crops & fertilizers), orders, deliveries, warehouses, and multi-currency payments — with
> correctness enforced in the schema itself. MySQL.

## The problem
An agri-tech operation runs on data: a customer places an order, a warehouse fulfills it, a payment settles
— sometimes in a foreign currency. A sloppy schema lets bad data slip in and quietly corrupt everything
downstream. So the goal was to model the whole operation *and* make invalid states impossible to insert,
rather than hoping the application layer catches every mistake.

## Design highlights
- **15 fully normalized tables** (master · transaction · junction) with clean referential integrity.
- **REGEX `CHECK` constraints** validate every ID format (e.g. `^CI[0-9]{3}$`) so malformed keys are rejected.
- **Supertype/subtype pattern:** a shared `MsProduct` parent specialized into `MsCrop` and `MsFertilizer`.
- **Multi-currency payments** via a `CurrencyRate` lookup with IDR conversion.
- Deliberate `ON DELETE` / `ON UPDATE` actions (CASCADE / RESTRICT) chosen per relationship's real semantics.

```mermaid
erDiagram
    MsProduct ||--o| MsCrop : "subtype"
    MsProduct ||--o| MsFertilizer : "subtype"
    MsCustomer ||--o{ MsOrder : places
    MsOrder ||--|{ OrderDetail : contains
    MsOrder ||--o{ MsDelivery : fulfilled_by
    MsPayment ||--o{ OrderPaymentAllocation : allocates
```

**Proudest of:** the **normalization rigor** — every table earns its place and the constraints make invalid
states unrepresentable. **What I'd add:** stored procedures/triggers/views for business logic, and a small
CRUD app on top.

## Files
- `schema_create_insert.sql` — DDL + seed data
- `scenario_queries.sql` — analytical/business queries
- `ERD.png` — entity-relationship diagram
- `normalization.xlsx` — normalization analysis (1NF → 3NF)
- `presentation-cover.png` · `report-preview.png` — write-up previews

## Run
```sql
SOURCE schema_create_insert.sql;
SOURCE scenario_queries.sql;
```
`MySQL` · 15 tables · normalization · REGEX constraints · supertype/subtype · multi-currency
