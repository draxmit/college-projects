-- Scenario 1. CAPITALISTIC PRICE INFLATION
UPDATE MsProduct AS p
JOIN (
    SELECT ProductID, SUM(Quantity) AS TotalQuantity
    FROM OrderDetail
    GROUP BY ProductID
) AS ps ON p.ProductID = ps.ProductID
SET p.UnitPrice = p.UnitPrice * 1.05
WHERE ps.TotalQuantity > 10000;

SELECT
    p.ProductID AS `Product`,
    p.UnitPrice AS `Capitalistic Updated Price`
FROM MsProduct AS p
JOIN (
    SELECT ProductID, SUM(Quantity) AS TotalQuantity
    FROM OrderDetail
    GROUP BY ProductID
    HAVING TotalQuantity > 10000
) AS updated ON p.ProductID = updated.ProductID;

-- Scenario 2. PERFORMANCE EVALUATION
UPDATE MsEmployee AS m
JOIN (
    SELECT 
        e2.EmployeeID AS ManagerID,
        e2.OutletID,
        SUM(od2.Quantity * p2.UnitPrice 
            * (1 - o2.DiscountRate)
            * (1 + o2.TaxRate)) AS ManagerTotal
    FROM MsEmployee e2
    JOIN MsOrder o2 ON e2.EmployeeID = o2.EmployeeID
    JOIN OrderDetail od2 ON od2.OrderID = o2.OrderID
    JOIN MsProduct p2 ON p2.ProductID = od2.ProductID
    WHERE e2.Position = 'Manager'
    GROUP BY e2.EmployeeID, e2.OutletID
) AS mgr ON m.EmployeeID = mgr.ManagerID
JOIN (
    SELECT 
        e1.OutletID,
        e1.EmployeeID,
        IFNULL(SUM(od1.Quantity * p1.UnitPrice 
                   * (1 - o1.DiscountRate)
                   * (1 + o1.TaxRate)), 0) AS EmpTotal
    FROM MsEmployee e1
    JOIN MsOrder o1 ON e1.EmployeeID = o1.EmployeeID
    JOIN OrderDetail od1 ON od1.OrderID = o1.OrderID
    JOIN MsProduct p1 ON p1.ProductID = od1.ProductID
    WHERE e1.Position <> 'Manager'
    GROUP BY e1.EmployeeID, e1.OutletID
) AS emp ON emp.OutletID = mgr.OutletID
SET m.Position = 'Intern of Humility'
WHERE emp.EmpTotal > mgr.ManagerTotal;

SELECT 
    EmployeeName AS `Name`,
    Position AS `Corporate Redemption Title`
FROM MsEmployee
WHERE Position = 'Intern of Humility';

-- Scenario 3. CRYPTO ASSETS SUMMARY
SELECT 
    r.CurrencyCode AS `Ticker`,
    SUM(p.IDRAmountPaid / r.RateToIDR) AS `Accumulated`
FROM MsPayment p
JOIN MsCurrencyRate r 
    ON p.CurrencyRateID = r.CurrencyRateID
GROUP BY r.CurrencyCode
ORDER BY Accumulated DESC;

-- Scenario 4. FERTILIZER WITH HIGHEST SALES IN EACH CITY
WITH FertilizerSales AS (
    SELECT 
        fz.FertilizerName,
        ct.CityID,
        ct.City,
        SUM(od.Quantity * pr.UnitPrice) AS TotalPrice
    FROM ORDERDETAIL od
    JOIN MSFERTILIZER fz ON od.ProductID = fz.ProductID
    JOIN MSORDER ord ON od.OrderID = ord.OrderID
    JOIN MSCUSTOMER cs ON ord.CustomerID = cs.CustomerID
    JOIN MSCITY ct ON cs.CityID = ct.CityID
    JOIN MSPRODUCT pr ON pr.ProductID = fz.ProductID
    GROUP BY ct.CityID, ct.City, fz.FertilizerName
)
SELECT 
    fs.City,
    fs.FertilizerName,
    fs.TotalPrice
FROM FertilizerSales fs
WHERE fs.TotalPrice = (
    SELECT MAX(sub.TotalPrice)
    FROM FertilizerSales sub
    WHERE sub.CityID = fs.CityID
)
ORDER BY fs.TotalPrice DESC;


-- Scenario 5. HIGHEST REVENUE PRODUCT PAID WITHIN SOLANA NETWORK
SELECT 
    pmt.PaymentMethod,
    pr.ProductType,
    COALESCE(fz.FertilizerName, cp.CropName) AS ProductName,
    SUM(od.Quantity) AS TotalQuantity,
    SUM(pmt.IDRAmountPaid) AS TotalRevenue
FROM MSPAYMENT pmt
JOIN ORDERPAYMENTALLOCATION opa ON pmt.PaymentID = opa.PaymentID
JOIN ORDERDETAIL od ON opa.OrderID = od.OrderID
JOIN MSPRODUCT pr ON od.ProductID = pr.ProductID
LEFT JOIN MSFERTILIZER fz ON pr.ProductID = fz.ProductID
LEFT JOIN MSCROP cp ON pr.ProductID = cp.ProductID
WHERE pmt.PaymentMethod = 'Solana Network'
GROUP BY pmt.PaymentMethod, pr.ProductType, fz.FertilizerName, cp.CropName
ORDER BY TotalRevenue DESC
LIMIT 1;


-- Scenario 6. MONTHLY REVENUE FOR EACH PRODUCT TYPE
SELECT 
    DATE_FORMAT(pmt.PaymentDate, '%M') AS Month,
    pr.ProductType,
    SUM(od.Quantity) AS TotalQuantity,
    SUM(pmt.IDRAmountPaid) AS TotalRevenue
FROM MSPAYMENT pmt
JOIN ORDERPAYMENTALLOCATION opa ON pmt.PaymentID = opa.PaymentID
JOIN ORDERDETAIL od ON opa.OrderID = od.OrderID
JOIN MSPRODUCT pr ON od.ProductID = pr.ProductID
GROUP BY DATE_FORMAT(pmt.PaymentDate, '%M'), pr.ProductType;