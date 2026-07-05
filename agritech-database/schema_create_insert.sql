DROP DATABASE IF EXISTS AOLagritech;
CREATE DATABASE AOLagritech;
USE AOLagritech;

CREATE TABLE MsCity (
  CityID CHAR(6) PRIMARY KEY CHECK (CityID REGEXP '^CI[0-9]{3}$'),
  City VARCHAR(50) NOT NULL,
  Region VARCHAR(50) NOT NULL,
  UNIQUE (City, Region)
);

CREATE TABLE MsOutlet (
  OutletID CHAR(6) PRIMARY KEY CHECK (OutletID REGEXP '^OU[0-9]{3}$'),
  OutletName VARCHAR(100) NOT NULL,
  Address VARCHAR(150) NOT NULL,
  CityID CHAR(6) NOT NULL CHECK (CityID REGEXP '^CI[0-9]{3}$'),
  HomePhone VARCHAR(20) NOT NULL UNIQUE,
  Email VARCHAR(100) NOT NULL UNIQUE,
  UNIQUE (OutletName, CityID),
  FOREIGN KEY (CityID)
    REFERENCES MsCity(CityID)
    ON DELETE RESTRICT
    ON UPDATE CASCADE
);

CREATE TABLE MsCustomer (
  CustomerID CHAR(6) PRIMARY KEY CHECK (CustomerID REGEXP '^CU[0-9]{3}$'),
  CustomerName VARCHAR(100) NOT NULL,
  FarmAddress VARCHAR(150) NOT NULL,
  CityID CHAR(6) NOT NULL CHECK (CityID REGEXP '^CI[0-9]{3}$'),
  FarmAreaHa DECIMAL(10,2) NOT NULL CHECK (FarmAreaHa > 0),
  FOREIGN KEY (CityID)
    REFERENCES MsCity(CityID)
    ON DELETE RESTRICT
    ON UPDATE CASCADE
);

CREATE TABLE MsCustomerContact (
  CustomerContactID CHAR(6) PRIMARY KEY CHECK (CustomerContactID REGEXP '^CP[0-9]{3}$'),
  CustomerID CHAR(6) NOT NULL CHECK (CustomerID REGEXP '^CU[0-9]{3}$'),
  ContactPerson VARCHAR(100) NOT NULL,
  PhoneNumber VARCHAR(20) NOT NULL,
  Email VARCHAR(100) NOT NULL,
  UNIQUE (CustomerID, PhoneNumber),
  UNIQUE (CustomerID, Email),
  FOREIGN KEY (CustomerID)
    REFERENCES MsCustomer(CustomerID)
    ON DELETE CASCADE
    ON UPDATE CASCADE
);

CREATE TABLE MsWarehouse (
  WarehouseID CHAR(6) PRIMARY KEY CHECK (WarehouseID REGEXP '^WA[0-9]{3}$'),
  WarehouseName VARCHAR(100) NOT NULL,
  Address VARCHAR(150) NOT NULL,
  CapacityTon INT NOT NULL CHECK (CapacityTon > 0),
  CityID CHAR(6) NOT NULL CHECK (CityID REGEXP '^CI[0-9]{3}$'),
  UNIQUE (WarehouseName, CityID),
  FOREIGN KEY (CityID)
    REFERENCES MsCity(CityID)
    ON DELETE RESTRICT
    ON UPDATE CASCADE
);

CREATE TABLE MsCurrencyRate (
  CurrencyRateID CHAR(6) PRIMARY KEY CHECK (CurrencyRateID REGEXP '^CUR[0-9]{3}$'),
  CurrencyCode VARCHAR(10) NOT NULL,
  RateToIdr DECIMAL(18,4) NOT NULL CHECK (RateToIdr > 0),
  RateDate DATE NOT NULL
);

CREATE TABLE MsPayment (
  PaymentID CHAR(6) PRIMARY KEY CHECK (PaymentID REGEXP '^PA[0-9]{3}$'),
  PaymentDate DATE DEFAULT CURRENT_DATE NOT NULL,
  PaymentMethod VARCHAR(50) NOT NULL,
  CurrencyRateID CHAR(6) NOT NULL CHECK (CurrencyRateID REGEXP '^CUR[0-9]{3}$'),
  IDRAmountPaid DECIMAL(15,2) NOT NULL CHECK (IDRAmountPaid > 0),
  FOREIGN KEY (CurrencyRateID)
    REFERENCES MsCurrencyRate(CurrencyRateID)
    ON DELETE RESTRICT
    ON UPDATE CASCADE
);

CREATE TABLE MsProduct (
  ProductID CHAR(6) PRIMARY KEY CHECK (ProductID REGEXP '^(CRP|FRT)[0-9]{3}$'),
  ProductType VARCHAR(20) NOT NULL,
  UnitPrice DECIMAL(12,2) NOT NULL CHECK (UnitPrice > 0),
  Unit VARCHAR(20) NOT NULL
);

CREATE TABLE MsCrop (
  ProductID CHAR(6) PRIMARY KEY CHECK (ProductID REGEXP '^CRP[0-9]{3}$'),
  CropName VARCHAR(100) NOT NULL,
  Grade VARCHAR(50) NOT NULL,
  Season VARCHAR(50) NOT NULL,
  UNIQUE (CropName, Grade, Season),
  FOREIGN KEY (ProductID)
    REFERENCES MsProduct(ProductID)
    ON DELETE CASCADE
    ON UPDATE CASCADE
);

CREATE TABLE MsFertilizer (
  ProductID CHAR(6) PRIMARY KEY CHECK (ProductID REGEXP '^FRT[0-9]{3}$'),
  FertilizerName VARCHAR(100) NOT NULL,
  Manufacturer VARCHAR(100) NOT NULL,
  UNIQUE (FertilizerName, Manufacturer),
  FOREIGN KEY (ProductID)
    REFERENCES MsProduct(ProductID)
    ON DELETE CASCADE
    ON UPDATE CASCADE
);

CREATE TABLE MsEmployee (
  EmployeeID CHAR(6) PRIMARY KEY CHECK (EmployeeID REGEXP '^EM[0-9]{3}$'),
  EmployeeName VARCHAR(100) NOT NULL,
  Position VARCHAR(50) NOT NULL,
  PhoneNumber VARCHAR(20) NOT NULL UNIQUE,
  Email VARCHAR(100) NOT NULL UNIQUE,
  OutletID CHAR(6) NOT NULL CHECK (OutletID REGEXP '^OU[0-9]{3}$'),
  FOREIGN KEY (OutletID)
    REFERENCES MsOutlet(OutletID)
    ON DELETE RESTRICT
    ON UPDATE CASCADE
);

CREATE TABLE MsOrder (
  OrderID CHAR(6) PRIMARY KEY CHECK (OrderID REGEXP '^OR[0-9]{3}$'),
  CustomerID CHAR(6) NOT NULL CHECK (CustomerID REGEXP '^CU[0-9]{3}$'),
  EmployeeID CHAR(6) NOT NULL CHECK (EmployeeID REGEXP '^EM[0-9]{3}$'),
  OrderDate DATE DEFAULT CURRENT_DATE NOT NULL,
  OrderStatus VARCHAR(50) NOT NULL,
  DiscountRate DECIMAL(5,2) DEFAULT 0 CHECK (DiscountRate >= 0),
  TaxRate DECIMAL(5,2) DEFAULT 0.11 CHECK (TaxRate >= 0),
  FOREIGN KEY (CustomerID)
    REFERENCES MsCustomer(CustomerID)
    ON DELETE RESTRICT
    ON UPDATE CASCADE,
  FOREIGN KEY (EmployeeID)
    REFERENCES MsEmployee(EmployeeID)
    ON DELETE RESTRICT
    ON UPDATE CASCADE
);

CREATE TABLE MsDelivery (
  DeliveryID CHAR(6) PRIMARY KEY CHECK (DeliveryID REGEXP '^DE[0-9]{3}$'),
  DeliveryDate DATE NOT NULL,
  DeliveryServiceCompany VARCHAR(100) NOT NULL,
  DeliveryStatus VARCHAR(50) NOT NULL,
  WarehouseID CHAR(6) NOT NULL CHECK (WarehouseID REGEXP '^WA[0-9]{3}$'),
  DeliveryFee DECIMAL(12,2) NOT NULL CHECK (DeliveryFee >= 0),
  FOREIGN KEY (WarehouseID)
    REFERENCES MsWarehouse(WarehouseID)
    ON DELETE RESTRICT
    ON UPDATE CASCADE
);

CREATE TABLE OrderDetail (
  OrderID CHAR(6) NOT NULL CHECK (OrderID REGEXP '^OR[0-9]{3}$'),
  ProductID CHAR(6) NOT NULL CHECK (ProductID REGEXP '^(CRP|FRT)[0-9]{3}$'),
  DeliveryID CHAR(6) NOT NULL CHECK (DeliveryID REGEXP '^DE[0-9]{3}$'),
  Quantity INT NOT NULL CHECK (Quantity > 0),
  PRIMARY KEY (OrderID, ProductID, DeliveryID),
  FOREIGN KEY (OrderID)
    REFERENCES MsOrder(OrderID)
    ON DELETE CASCADE
    ON UPDATE CASCADE,
  FOREIGN KEY (ProductID)
    REFERENCES MsProduct(ProductID)
    ON DELETE RESTRICT
    ON UPDATE CASCADE,
  FOREIGN KEY (DeliveryID)
    REFERENCES MsDelivery(DeliveryID)
    ON DELETE RESTRICT
    ON UPDATE CASCADE
);

CREATE TABLE OrderPaymentAllocation (
  PaymentID CHAR(6) NOT NULL CHECK (PaymentID REGEXP '^PA[0-9]{3}$'),
  OrderID CHAR(6) NOT NULL CHECK (OrderID REGEXP '^OR[0-9]{3}$'),
  PRIMARY KEY (PaymentID, OrderID),
  FOREIGN KEY (PaymentID)
    REFERENCES MsPayment(PaymentID)
    ON DELETE CASCADE
    ON UPDATE CASCADE,
  FOREIGN KEY (OrderID)
    REFERENCES MsOrder(OrderID)
    ON DELETE CASCADE
    ON UPDATE CASCADE
);

CREATE TABLE DeliveryPaymentAllocation (
  PaymentID CHAR(6) NOT NULL CHECK (PaymentID REGEXP '^PA[0-9]{3}$'),
  DeliveryID CHAR(6) NOT NULL CHECK (DeliveryID REGEXP '^DE[0-9]{3}$'),
  PRIMARY KEY (PaymentID, DeliveryID),
  FOREIGN KEY (PaymentID)
    REFERENCES MsPayment(PaymentID)
    ON DELETE CASCADE
    ON UPDATE CASCADE,
  FOREIGN KEY (DeliveryID)
    REFERENCES MsDelivery(DeliveryID)
    ON DELETE CASCADE
    ON UPDATE CASCADE
);

INSERT INTO MsCity (CityID, City, Region)
VALUES
('CI001', 'Jakarta Pusat', 'DKI Jakarta'),
('CI002', 'Jakarta Timur', 'DKI Jakarta'),
('CI003', 'Surabaya', 'Jawa Timur'),
('CI004', 'Bandung', 'Jawa Barat'),
('CI005', 'Medan', 'Sumatera Utara'),
('CI006', 'Yogyakarta', 'DI Yogyakarta'),
('CI007', 'Pekanbaru', 'Riau'),
('CI008', 'Semarang', 'Jawa Tengah');

INSERT INTO MsWarehouse (WarehouseID, WarehouseName, Address, CityID, CapacityTon)
VALUES
('WA001', 'Gudang Utama Bandung', 'Jl. Industri No. 12', 'CI004', 550),
('WA002', 'Gudang Surabaya Barat', 'Jl. Pergudangan No. 5', 'CI003', 500),
('WA003', 'Gudang Medan Timur', 'Jl. Pelabuhan No. 8', 'CI005', 500),
('WA004', 'Gudang Jakarta Timur', 'Jl. Raya Fatmawati No. 101', 'CI002', 550),
('WA005', 'Gudang Yogyakarta', 'Jl. Ringroad Utara No. 77', 'CI006', 450);

INSERT INTO MsOutlet (OutletID, OutletName, Address, CityID, HomePhone, Email)
VALUES
('OU001', 'Outlet Agro Nusantara Jakarta', 'Jl. Merdeka No. 45', 'CI001', '(021) 7654321', 'info@agronusantarajakarta.co.id'),
('OU002', 'Outlet Pupuk Sejahtera Surabaya', 'Jl. Ahmad Yani No. 12', 'CI003', '(031) 8765432', 'info@pupuksejahterasby.co.id'),
('OU003', 'Outlet Tani Mandiri Bandung', 'Jl. Asia Afrika No. 88', 'CI004', '(022) 2345678', 'info@tanibandiribdg.co.id'),
('OU004', 'Outlet Agro Prima Medan', 'Jl. Gatot Subroto No. 22', 'CI005', '(061) 4567890', 'info@agroprimamedan.co.id'),
('OU005', 'Outlet Pangan Lestari Yogyakarta', 'Jl. Malioboro No. 10', 'CI006', '(0274) 987654', 'info@panganlestariyogya.co.id');

INSERT INTO MsCustomer (CustomerID, CustomerName, FarmAddress, CityID, FarmAreaHa)
VALUES
('CU001', 'PT Agro Nusantara', 'Jl. Merdeka No. 45', 'CI001', 120.00),
('CU002', 'PT Pangan Lestari', 'Jl. Ahmad Yani No. 12', 'CI003', 80.00),
('CU003', 'CV Tani Mandiri', 'Jl. Asia Afrika No. 88', 'CI004', 65.00),
('CU004', 'PT Agro Prima Medan', 'Jl. Gatot Subroto No. 22', 'CI005', 95.00),
('CU005', 'PT Lumbung Sejahtera', 'Jl. Malioboro No. 10', 'CI006', 140.00),
('CU006', 'PT Sawah Makmur', 'Jl. Sudirman No. 50', 'CI007', 110.00),
('CU007', 'PT Nusantara Harvest', 'Jl. Diponegoro No. 7', 'CI008', 90.00);

INSERT INTO MsCustomerContact (CustomerContactID, CustomerID, ContactPerson, PhoneNumber, Email)
VALUES
('CP001', 'CU001', 'Fajar Ramadhan', '628195822412', 'fajar.r@pt.co.id'),
('CP002', 'CU002', 'Intan Maharani', '628124942603', 'i.maharani@pt.co.id'),
('CP003', 'CU003', 'Galih Permana', '628113356886', 'galih.p@cv.co.id'),
('CP004', 'CU004', 'Lina Rosanti', '628146913810', 'lina.rosanti@pt.co.id'),
('CP005', 'CU005', 'Arief Nugroho', '628142868828', 'arief.n@pt.co.id'),
('CP006', 'CU006', 'Maya Sari', '628139958838', 'mayasari@pt.co.id'),
('CP007', 'CU007', 'Dimas Kurniawan', '628128728463', 'dimas.k@pt.co.id');

INSERT INTO MsProduct (ProductID, ProductType, UnitPrice, Unit)
VALUES
('CRP001', 'Crop', 4500.00, 'Kg'),
('CRP002', 'Crop', 5500.00, 'Kg'),
('CRP003', 'Crop', 6000.00, 'Kg'),
('CRP004', 'Crop', 6000.00, 'Kg'),
('CRP005', 'Crop', 5500.00, 'Kg'),
('FRT001', 'Fertilizer', 3500.00, 'Kg'),
('FRT002', 'Fertilizer', 3000.00, 'Kg'),
('FRT003', 'Fertilizer', 3500.00, 'Kg'),
('FRT004', 'Fertilizer', 2700.00, 'Kg'),
('FRT005', 'Fertilizer', 2500.00, 'Kg');

INSERT INTO MsCrop (ProductID, CropName, Grade, Season)
VALUES
('CRP001', 'Padi Ciherang', 'Premium', 'Musim Kemarau'),
('CRP002', 'Jagung Pioneer', 'Standar', 'Musim Kemarau'),
('CRP003', 'Kedelai Anjasmoro', 'Premium', 'Sepanjang Tahun'),
('CRP004', 'Padi IR64', 'Ekonomi', 'Musim Hujan'),
('CRP005', 'Jagung Hibrida', 'Premium', 'Sepanjang Tahun');

INSERT INTO MsFertilizer (ProductID, FertilizerName, Manufacturer)
VALUES
('FRT001', 'Urea Petro', 'PT Pupuk Indonesia'),
('FRT002', 'NPK Phonska', 'PT Petrokimia Gresik'),
('FRT003', 'ZA Kujang', 'PT Pupuk Kujang'),
('FRT004', 'SP-36 Sriwijaya', 'PT Pupuk Sriwijaya'),
('FRT005', 'KCL Iskandar', 'PT Pupuk Iskandar Muda');

INSERT INTO MsEmployee (EmployeeID, EmployeeName, Position, PhoneNumber, Email, OutletID)
VALUES
('EM001', 'Andi Wijaya', 'Manager', '628114265799', 'andi@outlet.co.id', 'OU001'),
('EM002', 'Rina Kartika', 'Manager', '628113999315', 'rina@outlet.co.id', 'OU002'),
('EM003', 'Budi Santoso', 'Manager', '628122575562', 'budi@outlet.co.id', 'OU003'),
('EM004', 'Siti Nurhaliza', 'Manager', '628139345092', 'siti@outlet.co.id', 'OU004'),
('EM005', 'Agus Prabowo', 'Manager', '628141227216', 'agus@outlet.co.id', 'OU005'),
('EM006', 'Citra Lestari', 'Sales', '628177827638', 'citra@outlet.co.id', 'OU001'),
('EM007', 'Dian Pramudita', 'Logistics', '628185329037', 'dian@outlet.co.id', 'OU005'),
('EM008', 'Eko Saputra', 'Finance', '628166306997', 'eko@outlet.co.id', 'OU004'),
('EM009', 'Hendra Wijaya', 'Admin', '628189089901', 'hendra@outlet.co.id', 'OU001'),
('EM010', 'Lestari Ayu', 'Supervisor', '628131429110', 'lestari@outlet.co.id', 'OU003');

INSERT INTO MsDelivery (DeliveryID, DeliveryDate, DeliveryServiceCompany, DeliveryStatus, WarehouseID, DeliveryFee)
VALUES
('DE001', '2025-02-11', 'TIKI Express', 'Delivered', 'WA003', 1265108.00),
('DE002', '2025-02-12', 'SiCepat Cargo', 'Pending', 'WA001', 1935740.00),
('DE003', '2025-08-24', 'Ninja Xpress', 'Delivered', 'WA005', 1725965.00),
('DE004', '2025-08-25', 'J&T Cargo', 'Delivered', 'WA001', 1385333.00),
('DE005', '2025-02-28', 'J&T Cargo', 'Delivered', 'WA001', 874660.00),
('DE006', '2025-03-01', 'JNE Logistics', 'Shipped', 'WA001', 1524680.00),
('DE007', '2025-09-02', 'TIKI Express', 'Pending', 'WA003', 1630985.00),
('DE008', '2025-09-03', 'TIKI Express', 'Pending', 'WA001', 1734048.00),
('DE009', '2025-09-22', 'J&T Cargo', 'Delivered', 'WA004', 1697564.00),
('DE010', '2025-02-21', 'TIKI Express', 'Pending', 'WA005', 901793.00),
('DE011', '2025-01-09', 'Ninja Xpress', 'Shipped', 'WA002', 1518463.00),
('DE012', '2025-08-06', 'SiCepat Cargo', 'Pending', 'WA002', 898244.00),
('DE013', '2025-08-07', 'J&T Cargo', 'Shipped', 'WA002', 1554553.00),
('DE014', '2025-05-08', 'J&T Cargo', 'Delivered', 'WA005', 1724049.00),
('DE015', '2025-05-09', 'Ninja Xpress', 'Pending', 'WA005', 519535.00),
('DE016', '2025-03-23', 'SiCepat Cargo', 'Delivered', 'WA001', 1663085.00),
('DE017', '2025-04-16', 'JNE Logistics', 'Shipped', 'WA004', 606533.00),
('DE018', '2025-04-17', 'JNE Logistics', 'Delivered', 'WA001', 520278.00),
('DE019', '2025-01-22', 'Ninja Xpress', 'Shipped', 'WA005', 1674160.00),
('DE020', '2025-05-18', 'TIKI Express', 'Shipped', 'WA004', 966477.00),
('DE021', '2025-06-20', 'JNE Logistics', 'Delivered', 'WA001', 1056723.00),
('DE022', '2025-09-25', 'JNE Logistics', 'Shipped', 'WA003', 1404496.00),
('DE023', '2025-06-05', 'J&T Cargo', 'Pending', 'WA005', 1401540.00),
('DE024', '2025-06-06', 'J&T Cargo', 'Shipped', 'WA003', 1580981.00),
('DE025', '2025-02-08', 'Ninja Xpress', 'Delivered', 'WA004', 1960360.00),
('DE026', '2025-08-23', 'J&T Cargo', 'Shipped', 'WA004', 1784825.00),
('DE027', '2025-08-23', 'JNE Logistics', 'Shipped', 'WA004', 1422479.00);

INSERT INTO MsOrder (OrderID, CustomerID, EmployeeID, OrderDate, OrderStatus, DiscountRate, TaxRate)
VALUES
('OR001', 'CU004', 'EM004', '2025-02-10', 'Pending', 0.13, 0.08),
('OR002', 'CU002', 'EM002', '2025-08-08', 'Pending', 0.04, 0.07),
('OR003', 'CU007', 'EM005', '2025-02-27', 'Processing', 0.07, 0.08),
('OR004', 'CU007', 'EM010', '2025-09-01', 'Completed', 0.02, 0.09),
('OR005', 'CU007', 'EM003', '2025-09-21', 'Pending', 0.04, 0.08),
('OR006', 'CU004', 'EM004', '2025-02-20', 'Pending', 0.06, 0.07),
('OR007', 'CU001', 'EM006', '2025-01-08', 'Pending', 0.14, 0.11),
('OR008', 'CU007', 'EM010', '2025-08-05', 'Completed', 0.14, 0.12),
('OR009', 'CU004', 'EM004', '2025-05-07', 'Completed', 0.09, 0.09),
('OR010', 'CU002', 'EM002', '2025-03-22', 'Processing', 0.13, 0.10),
('OR011', 'CU005', 'EM007', '2025-04-15', 'Completed', 0.10, 0.07),
('OR012', 'CU001', 'EM009', '2025-01-21', 'Processing', 0.03, 0.07),
('OR013', 'CU007', 'EM003', '2025-05-17', 'Pending', 0.12, 0.06),
('OR014', 'CU006', 'EM008', '2025-06-19', 'Pending', 0.02, 0.12),
('OR015', 'CU001', 'EM006', '2025-09-24', 'Completed', 0.10, 0.12),
('OR016', 'CU004', 'EM004', '2025-06-04', 'Processing', 0.08, 0.05),
('OR017', 'CU002', 'EM002', '2025-02-07', 'Processing', 0.06, 0.09),
('OR018', 'CU005', 'EM005', '2025-08-22', 'Pending', 0.12, 0.10);

INSERT INTO OrderDetail (OrderID, ProductID, DeliveryID, Quantity)
VALUES
('OR001', 'CRP002', 'DE001', 27496),
('OR001', 'CRP005', 'DE001', 21215),
('OR001', 'CRP001', 'DE001', 13845),
('OR001', 'CRP001', 'DE002', 30673),
('OR001', 'FRT002', 'DE002', 23585),
('OR002', 'CRP003', 'DE003', 24373),
('OR002', 'CRP005', 'DE003', 42343),
('OR002', 'FRT001', 'DE003', 10008),
('OR002', 'CRP004', 'DE004', 49052),
('OR002', 'CRP005', 'DE004', 26476),
('OR002', 'FRT001', 'DE004', 27338),
('OR003', 'CRP005', 'DE005', 49909),
('OR003', 'CRP002', 'DE005', 34504),
('OR003', 'FRT005', 'DE005', 5018),
('OR003', 'CRP003', 'DE006', 25692),
('OR003', 'CRP002', 'DE006', 47182),
('OR003', 'FRT004', 'DE006', 7267),
('OR004', 'CRP003', 'DE007', 38711),
('OR004', 'CRP001', 'DE007', 26246),
('OR004', 'FRT001', 'DE007', 24277),
('OR004', 'CRP001', 'DE008', 25003),
('OR005', 'CRP004', 'DE009', 36677),
('OR005', 'FRT004', 'DE009', 16609),
('OR006', 'CRP002', 'DE010', 37648),
('OR006', 'CRP003', 'DE010', 40318),
('OR006', 'FRT001', 'DE010', 19520),
('OR007', 'CRP001', 'DE011', 20789),
('OR007', 'CRP002', 'DE011', 35586),
('OR008', 'CRP005', 'DE012', 45533),
('OR008', 'FRT001', 'DE012', 6643),
('OR008', 'CRP005', 'DE013', 15250),
('OR008', 'FRT001', 'DE013', 27125),
('OR009', 'CRP003', 'DE014', 23386),
('OR009', 'CRP002', 'DE014', 27407),
('OR009', 'FRT003', 'DE014', 19982),
('OR009', 'CRP001', 'DE015', 45234),
('OR009', 'FRT002', 'DE015', 16436),
('OR010', 'CRP003', 'DE016', 17564),
('OR010', 'FRT002', 'DE016', 13924),
('OR011', 'CRP001', 'DE017', 10232),
('OR011', 'CRP002', 'DE017', 27167),
('OR011', 'FRT005', 'DE017', 28123),
('OR011', 'CRP005', 'DE018', 12361),
('OR011', 'FRT002', 'DE018', 19083),
('OR012', 'CRP002', 'DE019', 20649),
('OR012', 'FRT001', 'DE019', 10877),
('OR013', 'CRP003', 'DE020', 24915),
('OR013', 'CRP001', 'DE020', 22656),
('OR013', 'FRT001', 'DE020', 14146),
('OR014', 'CRP003', 'DE021', 30557),
('OR014', 'CRP005', 'DE021', 43516),
('OR014', 'FRT005', 'DE021', 11228),
('OR015', 'CRP001', 'DE022', 29681),
('OR015', 'CRP004', 'DE022', 31376),
('OR015', 'FRT005', 'DE022', 9170),
('OR016', 'CRP004', 'DE023', 38952),
('OR016', 'CRP002', 'DE023', 43500),
('OR016', 'FRT002', 'DE023', 26589),
('OR016', 'CRP002', 'DE024', 30343),
('OR016', 'FRT002', 'DE024', 5800),
('OR017', 'CRP002', 'DE025', 19671),
('OR017', 'CRP001', 'DE025', 37862),
('OR017', 'FRT005', 'DE025', 20222),
('OR018', 'CRP002', 'DE026', 41108),
('OR018', 'CRP003', 'DE026', 26203),
('OR018', 'FRT005', 'DE026', 20879),
('OR018', 'FRT001', 'DE026', 9534),
('OR018', 'CRP003', 'DE027', 32010);

INSERT INTO MsCurrencyRate (CurrencyRateID, CurrencyCode, RateToIDR, RateDate)
VALUES
('CUR001', 'IDRX', 1, '2025-02-10'),
('CUR002', 'IDRX', 1, '2025-02-11'),
('CUR003', 'IDRX', 1, '2025-02-08'),
('CUR004', 'IDRX', 1, '2025-08-23'),
('CUR005', 'IDRX', 1, '2025-08-24'),
('CUR006', 'IDRX', 1, '2025-08-07'),
('CUR007', 'IDRX', 1, '2025-02-27'),
('CUR008', 'IDRX', 1, '2025-02-28'),
('CUR009', 'IDRX', 1, '2025-02-26'),
('CUR010', 'IDRX', 1, '2025-09-01'),
('CUR011', 'IDRX', 1, '2025-09-02'),
('CUR012', 'IDRX', 1, '2025-08-31'),
('CUR013', 'IDRX', 1, '2025-09-21'),
('CUR014', 'SOL', 3000390, '2025-09-20'),
('CUR015', 'IDRX', 1, '2025-02-20'),
('CUR016', 'USDT', 14555, '2025-02-19'),
('CUR017', 'IDRX', 1, '2025-01-08'),
('CUR018', 'IDRX', 1, '2025-01-07'),
('CUR019', 'IDRX', 1, '2025-08-04'),
('CUR020', 'IDRX', 1, '2025-08-06'),
('CUR021', 'IDRX', 1, '2025-08-04'),
('CUR022', 'IDRX', 1, '2025-05-07'),
('CUR023', 'IDRX', 1, '2025-05-08'),
('CUR024', 'IDRX', 1, '2025-05-06'),
('CUR025', 'IDRX', 1, '2025-03-22'),
('CUR026', 'IDRX', 1, '2025-03-21'),
('CUR027', 'XRP', 8960, '2025-03-21'),
('CUR028', 'IDRX', 1, '2025-04-15'),
('CUR029', 'IDRX', 1, '2025-04-16'),
('CUR030', 'IDRX', 1, '2025-04-14'),
('CUR031', 'IDRX', 1, '2025-01-21'),
('CUR032', 'SOL', 2999234, '2025-01-20'),
('CUR033', 'IDRX', 1, '2025-05-17'),
('CUR034', 'SOL', 3000243, '2025-05-16'),
('CUR035', 'IDRX', 1, '2025-05-16'),
('CUR036', 'USDT', 14552, '2025-05-16'),
('CUR037', 'IDRX', 1, '2025-06-19'),
('CUR038', 'IDRX', 1, '2025-09-24'),
('CUR039', 'XRP', 7617, '2025-09-23'),
('CUR040', 'IDRX', 1, '2025-06-04'),
('CUR041', 'IDRX', 1, '2025-06-05'),
('CUR042', 'IDRX', 1, '2025-06-03'),
('CUR043', 'IDRX', 1, '2025-02-07'),
('CUR044', 'IDRX', 1, '2025-02-06'),
('CUR045', 'SOL', 2999553, '2025-02-06'),
('CUR046', 'IDRX', 1, '2025-08-21'),
('CUR047', 'XRP', 7951, '2025-08-21');

INSERT INTO MsPayment (PaymentID, PaymentDate, PaymentMethod, CurrencyRateID, IDRAmountPaid)
VALUES
('PA001', '2025-02-11', 'Solana Network', 'CUR001', 1265108),
('PA002', '2025-02-12', 'BCQR', 'CUR002', 1935740),
('PA003', '2025-02-10', 'BCQR', 'CUR003', 184194910),
('PA004', '2025-02-10', 'BCQR', 'CUR003', 316665917),
('PA005', '2025-08-24', 'BCQR', 'CUR004', 1725965),
('PA006', '2025-08-25', 'Solana Network', 'CUR005', 1385333),
('PA007', '2025-08-23', 'BCQR', 'CUR006', 871648125),
('PA008', '2025-02-28', 'Solana Network', 'CUR007', 874660),
('PA009', '2025-03-01', 'BCQR', 'CUR008', 1524680),
('PA010', '2025-02-27', 'BCQR', 'CUR009', 796484680),
('PA011', '2025-09-02', 'BCQR', 'CUR010', 1630985),
('PA012', '2025-09-03', 'BCQR', 'CUR011', 1734048),
('PA013', '2025-09-01', 'BCQR', 'CUR012', 330804025),
('PA014', '2025-09-01', 'BCQR', 'CUR012', 268433743),
('PA015', '2025-09-22', 'Solana Network', 'CUR013', 1697564),
('PA016', '2025-09-21', 'BCQR', 'CUR014', 245238244),
('PA017', '2025-02-21', 'Solana Network', 'CUR015', 901793),
('PA018', '2025-02-20', 'BCQR', 'CUR016', 320638254),
('PA019', '2025-02-20', 'Solana Network', 'CUR016', 140169016),
('PA020', '2025-01-09', 'Solana Network', 'CUR017', 1518463),
('PA021', '2025-01-08', 'Solana Network', 'CUR018', 163937533),
('PA022', '2025-01-08', 'BCQR', 'CUR018', 141970719),
('PA023', '2025-08-06', 'BCQR', 'CUR019', 898244),
('PA024', '2025-08-07', 'Solana Network', 'CUR020', 1554553),
('PA025', '2025-08-05', 'BCQR', 'CUR021', 363739477),
('PA026', '2025-05-08', 'BCQR', 'CUR022', 1724049),
('PA027', '2025-05-09', 'BCQR', 'CUR023', 519535),
('PA028', '2025-05-07', 'BCQR', 'CUR024', 615246805),
('PA029', '2025-03-23', 'Solana Network', 'CUR025', 1663085),
('PA030', '2025-03-22', 'Solana Network', 'CUR026', 62023831),
('PA031', '2025-03-22', 'RippleNet', 'CUR027', 53591339),
('PA032', '2025-04-16', 'Solana Network', 'CUR028', 606533),
('PA033', '2025-04-17', 'Solana Network', 'CUR029', 520278),
('PA034', '2025-04-15', 'Solana Network', 'CUR030', 386754475),
('PA035', '2025-01-22', 'Solana Network', 'CUR031', 1674160),
('PA036', '2025-01-21', 'Solana Network', 'CUR032', 141025700),
('PA037', '2025-05-18', 'BCQR', 'CUR033', 966477),
('PA038', '2025-05-17', 'Solana Network', 'CUR034', 93167983),
('PA039', '2025-05-17', 'Solana Network', 'CUR035', 85121222),
('PA040', '2025-05-17', 'BCQR', 'CUR036', 104301622),
('PA041', '2025-06-20', 'BCQR', 'CUR037', 1056723),
('PA042', '2025-09-25', 'Solana Network', 'CUR038', 1404496),
('PA043', '2025-09-24', 'RippleNet', 'CUR039', 832412549),
('PA044', '2025-06-05', 'Solana Network', 'CUR040', 1401540),
('PA045', '2025-06-06', 'BCQR', 'CUR041', 1580981),
('PA046', '2025-06-04', 'BCQR', 'CUR042', 212687844),
('PA047', '2025-06-04', 'BCQR', 'CUR042', 166722975),
('PA048', '2025-06-04', 'BCQR', 'CUR042', 323257098),
('PA049', '2025-02-08', 'BCQR', 'CUR043', 960360),
('PA050', '2025-02-07', 'Solana Network', 'CUR044', 125183937),
('PA051', '2025-02-07', 'BCQR', 'CUR045', 140453936),
('PA052', '2025-08-23', 'BCQR', 'CUR006', 70824886),
('PA053', '2025-08-24', 'BCQR', 'CUR004', 3207304),
('PA054', '2025-08-22', 'Solana Network', 'CUR046', 284263794),
('PA055', '2025-08-22', 'BCQR', 'CUR047', 343904899),
('PA056', '2025-02-09', 'BCQR', 'CUR044', 1000000);

INSERT INTO OrderPaymentAllocation (PaymentID, OrderID)
VALUES
('PA003', 'OR001'),
('PA004', 'OR001'),
('PA007', 'OR002'),
('PA010', 'OR003'),
('PA013', 'OR004'),
('PA014', 'OR004'),
('PA016', 'OR005'),
('PA018', 'OR006'),
('PA019', 'OR006'),
('PA021', 'OR007'),
('PA022', 'OR007'),
('PA025', 'OR008'),
('PA028', 'OR009'),
('PA030', 'OR010'),
('PA031', 'OR010'),
('PA034', 'OR011'),
('PA036', 'OR012'),
('PA038', 'OR013'),
('PA039', 'OR013'),
('PA040', 'OR013'),
('PA043', 'OR014'),
('PA043', 'OR015'),
('PA046', 'OR016'),
('PA047', 'OR016'),
('PA048', 'OR016'),
('PA050', 'OR017'),
('PA051', 'OR017'),
('PA052', 'OR017'),
('PA054', 'OR018'),
('PA055', 'OR018');

INSERT INTO DeliveryPaymentAllocation (PaymentID, DeliveryID)
VALUES
('PA001', 'DE001'),
('PA002', 'DE002'),
('PA005', 'DE003'),
('PA006', 'DE004'),
('PA008', 'DE005'),
('PA009', 'DE006'),
('PA011', 'DE007'),
('PA012', 'DE008'),
('PA015', 'DE009'),
('PA017', 'DE010'),
('PA020', 'DE011'),
('PA023', 'DE012'),
('PA024', 'DE013'),
('PA026', 'DE014'),
('PA027', 'DE015'),
('PA029', 'DE016'),
('PA032', 'DE017'),
('PA033', 'DE018'),
('PA035', 'DE019'),
('PA037', 'DE020'),
('PA041', 'DE021'),
('PA042', 'DE022'),
('PA044', 'DE023'),
('PA045', 'DE024'),
('PA049', 'DE025'),
('PA053', 'DE026'),
('PA053', 'DE027'),
('PA056', 'DE025');
