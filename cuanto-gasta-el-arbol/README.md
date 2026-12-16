# ¿Cuánto cuesta dejar el árbol prendido toda la noche? 🎄💡

Un **enchufe inteligente con medidor de consumo** va entre la pared y la serie: mide el voltaje y la corriente, los multiplica y te manda los **watts** (y los kWh acumulados) a la app del cel. También le puedes poner **horario** para que se apague solo.

Video: [YouTube Shorts](https://youtube.com/@chispatronica) · [TikTok](https://www.tiktok.com/@chispatronica)

## El enchufe

| Pieza | Mercado Libre (afiliado) |
|---|---|
| Enchufe inteligente Sonoff S31 (wifi 2.4 GHz, mide consumo, horarios, Alexa/Google) | [Ver en Mercado Libre](https://meli.la/2YMq5xV) · o pega `UCVLMQ-263V` en el buscador de Mercado Libre |

> Link de afiliado: si compras por ahí, el canal recibe una pequeña comisión y a ti no te cuesta más. ¡Gracias! ⚡
>
> Ojo: la clavija del S31 trae **tierra (tres patas)**. Si tu contacto es de dos agujeros, usa uno con tierra o un adaptador. Sólo funciona con wifi de 2.4 GHz.

## Haz la cuenta tú

```
pesos = watts × horas ÷ 1000 × precio del kWh
```

Ejemplos (no son medición propia; rangos de [Xataka](https://www.xataka.com.mx/home/series-navidenas-led-incandescentes-cuales-mejores-consumen-electricidad) y tarifa 1 de CFE 2026 ≈ $1.11 por kWh en consumo básico y ≈ $4 en excedente):

| Serie | Watts (aprox.) | 12 h por noche | Temporada (1-dic a 6-ene, 37 noches) |
|---|---|---|---|
| LED de 100 luces | 4–10 W (ej. 5 W) | ≈ 7 centavos | ≈ $2.50 |
| Foquitos de antes (incandescentes) de 100 luces | 40–70 W (ej. 40 W) | ≈ 53 centavos | ≈ $20 (básico) · más de $70 si ya vas en excedente |

El precio del kWh depende de tu tarifa y de en qué escalón vas en tu recibo; revísalo en tu recibo de CFE. Los watts reales vienen en la etiqueta de la serie o, mejor, mídelos con el enchufe.

## Que se apague solo

En la app del enchufe (eWeLink para el Sonoff) crea un **horario**: apagar a las 2:00 am y prender al oscurecer. Si usas Home Assistant, el S31 también se puede integrar.

Hecho por [@chispatronica](https://www.tiktok.com/@chispatronica). Licencia MIT.
