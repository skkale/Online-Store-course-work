CREATE TABLE products (
    id INT PRIMARY KEY AUTO_INCREMENT,
    name VARCHAR(100),
    price DOUBLE
);
INSERT INTO products (name, price) 
VALUES ('Product1', 25.99), 
       ('Product2', 30.50), 
       ('Product3', 15.00);