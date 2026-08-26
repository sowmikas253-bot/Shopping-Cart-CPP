let products = [];
let cart = [];

fetch("products")
    .then(response => response.json())
    .then(data => {
        products = data;
        displayProducts();
    });

function displayProducts() {

    let box = document.getElementById("products");

    box.innerHTML = "";

    products.forEach(p => {

        box.innerHTML += `
            <div class="card">
                <img src="images/${p.image}">
                <h3>${p.name}</h3>
                <p>₹${p.price}</p>
                <button onclick="addToCart(${p.id})">
                    Add to Cart
                </button>
            </div>
        `;
    });
}

function addToCart(id) {

    let product = products.find(p => p.id == id);

    let item = cart.find(p => p.id == id);

    if (item) {
        item.quantity++;
    } else {
        cart.push({
            ...product,
            quantity: 1
        });
    }

    displayCart();
}

function displayCart() {

    let box = document.getElementById("cart");

    box.innerHTML = "";

    let total = 0;

    cart.forEach(item => {

        let amount =
            item.price * item.quantity;

        total += amount;

        box.innerHTML += `
            <div class="cart-item">
                ${item.name}
                × ${item.quantity}
                = ₹${amount}
            </div>
        `;
    });

    document.getElementById("total")
        .innerText = "Total: ₹" + total;
}

function placeOrder() {

    let name =
        document.getElementById("name").value;

    let phone =
        document.getElementById("phone").value;

    let address =
        document.getElementById("address").value;

    if (!name || !phone || !address || cart.length === 0) {
        document.getElementById("message")
            .innerText =
            "Please fill all details and add a product.";
        return;
    }

    let total = cart.reduce(
        (sum, item) =>
            sum + item.price * item.quantity,
        0
    );

    let productText = cart.map(
        item =>
            item.name + " x " + item.quantity
    ).join(", ");

    let formData = new URLSearchParams();

    formData.append("name", name);
    formData.append("phone", phone);
    formData.append("address", address);
    formData.append("products", productText);
    formData.append("total", total);

    fetch("order", {
        method: "POST",
        body: formData
    })
    .then(response => response.text())
    .then(result => {

        document.getElementById("message")
            .innerText = result;

        if (result.includes("successfully")) {
            cart = [];
            displayCart();
        }
    })
    .catch(error => {

        document.getElementById("message")
            .innerText = "Order failed";
    });
}