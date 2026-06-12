// App JS
document.addEventListener('DOMContentLoaded', function () {
    // Calcular subtotales automáticos
    document.querySelectorAll('#itemsContainer').forEach(container => {
        container.addEventListener('input', function (e) {
            if (e.target.matches('.precio, .iva') || e.target.matches('[name^="cantidad"]')) {
                const row = e.target.closest('.item-row');
                if (!row) return;
                const cantidad = parseFloat(row.querySelector('[name^="cantidad"]')?.value) || 1;
                const precio   = parseFloat(row.querySelector('.precio')?.value) || 0;
                const subtotal = cantidad * precio;
                const span     = row.querySelector('.subtotal-text');
                if (span) span.textContent = '$ ' + subtotal.toFixed(2).replace('.', ',');
            }
        });
    });
});
