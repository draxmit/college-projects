# Agritech Company Database

> A production-grade **relational database** for an agricultural-technology company — outlets, customers,
> products (crops & fertilizers), orders, deliveries, warehouses, and multi-currency payments.
> **Solo** technical work (teammates handled the presentation) · MySQL.

## The story
The assignment was "design a database for a business." I treated it like a real system: model the whole
agri-tech operation — from a customer placing an order, to warehouse fulfillment, to a payment settled in a
foreign currency — and enforce correctness *in the schema itself* so bad data simply can't be inserted. The
result is 15 normalized tables with regex-validated keys, a proper product hierarchy, and multi-currency
accounting.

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
- `presentation-cover.png` — presentation cover
- `report-preview.png` — a sample page from the course report

## Run
```sql
SOURCE schema_create_insert.sql;
SOURCE scenario_queries.sql;
```
`MySQL` · 15 tables · normalization · REGEX constraints · supertype/subtype · multi-currency
