let podaci = null;
function formatDatum(datum) {
    const [godina, mjesec, dan] = datum.split("-");
    return `${dan}.${mjesec}.${godina}.`;
}
async function ucitajPodatke() {
    try {
        const odgovor = await fetch("podaci.json");
        if (!odgovor.ok) {
            throw new Error("Nije moguće učitati podatke.");
        }
        podaci = await odgovor.json();
        prikaziOsnovnePodatke();
        prikaziUcestalost();
        prikaziNajcesceBrojeve();
        prikaziNajrjedeBrojeve();
        prikaziParove();
        prikaziTrojke();
        prikaziRezultate();
    }
    catch (greska) {
        console.error(greska);
        document.querySelector("main").insertAdjacentHTML(
            "afterbegin",
            "<p class='greska'>Greška pri učitavanju podataka. Provjerite je li C++ program napravio podaci.json i je li stranica pokrenuta preko lokalnog poslužitelja.</p>"
        );
    }
}

function prikaziOsnovnePodatke() {
    document.getElementById("broj-izvlacenja").textContent =
        podaci.brojIzvlacenja;
    document.getElementById("broj-brojeva").textContent =
        podaci.brojIzvlacenja * 7;
}

function prikaziUcestalost() {
    const tablica = document.getElementById("tablica-ucestalosti");
    tablica.innerHTML = "";
    podaci.ucestalost.forEach(function (element) {
        const redak = document.createElement("tr");
        redak.innerHTML = `
            <td>${element.broj}</td>
            <td>${element.pojavljivanja}</td>
        `;
        tablica.appendChild(redak);
    });
}

function prikaziNajcesceBrojeve() {
    const mjesto = document.getElementById("najcesci-brojevi");
    mjesto.innerHTML = "";
    const sortirani = [...podaci.ucestalost].sort(function (a, b) {
        return b.pojavljivanja - a.pojavljivanja || a.broj - b.broj;
    });
    for (let i = 0; i < 5; i++) {
        const element = sortirani[i];
        const redak = document.createElement("p");
        redak.textContent =
            (i + 1) + ". broj " + element.broj +
            " - " + element.pojavljivanja + " puta";
        mjesto.appendChild(redak);
    }
}

function prikaziNajrjedeBrojeve() {
    const mjesto = document.getElementById("najrjedi-brojevi");
    mjesto.innerHTML = "";
    const sortirani = [...podaci.ucestalost].sort(function (a, b) {
        return a.pojavljivanja - b.pojavljivanja || a.broj - b.broj;
    });
    for (let i = 0; i < 5; i++) {
        const element = sortirani[i];
        const redak = document.createElement("p");
        redak.textContent =
            (i + 1) + ". broj " + element.broj +
            " - " + element.pojavljivanja + " puta";
        mjesto.appendChild(redak);
    }
}

function prikaziParove() {
    const mjesto = document.getElementById("najcesci-parovi");
    mjesto.innerHTML = "";
    const sortirani = [...podaci.parovi].sort(function (a, b) {
        return b.pojavljivanja - a.pojavljivanja ||
            a.prvi - b.prvi ||
            a.drugi - b.drugi;
    });
    if (sortirani.length === 0) {
        mjesto.textContent = "Nema podataka o parovima.";
        return;
    }
    for (let i = 0; i < Math.min(5, sortirani.length); i++) {
        const element = sortirani[i];
        const redak = document.createElement("p");
        redak.textContent =
            element.prvi + " i " + element.drugi +
            " - " + element.pojavljivanja + " puta";
        mjesto.appendChild(redak);
    }
}

function prikaziTrojke() {
    const mjesto = document.getElementById("najcesce-trojke");
    mjesto.innerHTML = "";
    const sortirani = [...podaci.trojke].sort(function (a, b) {
        return b.pojavljivanja - a.pojavljivanja ||
            a.prvi - b.prvi ||
            a.drugi - b.drugi ||
            a.treci - b.treci;
    });
    if (sortirani.length === 0) {
        mjesto.textContent = "Nema podataka o trojkama.";
        return;
    }
    for (let i = 0; i < Math.min(5, sortirani.length); i++) {
        const element = sortirani[i];
        const redak = document.createElement("p");
        redak.textContent =
            element.prvi + ", " +
            element.drugi + ", " +
            element.treci +
            " - " + element.pojavljivanja + " puta";
        mjesto.appendChild(redak);
    }
}

function prikaziRezultate() {
    const tablica = document.getElementById("tablica-rezultata");
    tablica.innerHTML = "";
    podaci.izvlacenja.forEach(function (element) {
        const redak = document.createElement("tr");
        const datum = document.createElement("td");
        datum.textContent = formatDatum(element.datum);
        const kolo = document.createElement("td");
        kolo.textContent = element.kolo;
        const brojevi = document.createElement("td");
        brojevi.textContent = element.brojevi.join(", ");
        const dodatni = document.createElement("td");
        dodatni.textContent = element.dodatni;
        redak.appendChild(datum);
        redak.appendChild(kolo);
        redak.appendChild(brojevi);
        redak.appendChild(dodatni);
        tablica.appendChild(redak);
    });
}

function provjeriKombinaciju(kombinacija) {
    let najvisePogodaka = 0;
    podaci.izvlacenja.forEach(function (izvlacenje) {
        let pogodci = 0;
        kombinacija.forEach(function (broj) {
            if (izvlacenje.brojevi.includes(broj)) {
                pogodci++;
            }
        });
        if (pogodci > najvisePogodaka) {
            najvisePogodaka = pogodci;
        }
    });
    return najvisePogodaka;
}

function generirajKombinacije() {
    if (podaci === null) {
        alert("Podaci još nisu učitani.");
        return;
    }

    const unos = document.getElementById("broj-kombinacija");
    const brojKombinacija = Number(unos.value);
    const mjesto = document.getElementById("generirane-kombinacije");
    mjesto.innerHTML = "";

    if (!Number.isInteger(brojKombinacija) ||
        brojKombinacija < 1 ||
        brojKombinacija > 1000) {
        mjesto.textContent = "Unesite cijeli broj od 1 do 1000.";
        return;
    }

    let najboljaKombinacija = [];
    let najvisePogodaka = -1;
    let najboljiDodatniBroj = 0;

    for (let i = 0; i < brojKombinacija; i++) {
        let kombinacija = [];

        while (kombinacija.length < 7) {
            const broj = Math.floor(Math.random() * 35) + 1;
            if (!kombinacija.includes(broj)) {
                kombinacija.push(broj);
            }
        }

        kombinacija.sort(function (a, b) {
            return a - b;
        });

        let dodatniBroj;
        do {
            dodatniBroj = Math.floor(Math.random() * 35) + 1;
        } while (kombinacija.includes(dodatniBroj));

        const pogodci = provjeriKombinaciju(kombinacija);

        if (pogodci > najvisePogodaka) {
            najvisePogodaka = pogodci;
            najboljaKombinacija = kombinacija.slice();
            najboljiDodatniBroj = dodatniBroj;
        }

        const redak = document.createElement("p");
        redak.textContent =
            "Kombinacija " + (i + 1) + ": " +
            kombinacija.join(", ") +
            " | Dodatni broj: " + dodatniBroj +
            " | Najviše povijesnih pogodaka: " + pogodci;

        mjesto.appendChild(redak);
    }

    const naslov = document.createElement("h3");
    naslov.textContent = "Najbolja generirana kombinacija";
    mjesto.appendChild(naslov);

    const najboljiRedak = document.createElement("p");
    najboljiRedak.textContent =
        najboljaKombinacija.join(", ") +
        " | Dodatni broj: " + najboljiDodatniBroj +
        " | Povijesni pogoci: " + najvisePogodaka;

    mjesto.appendChild(najboljiRedak);
}

document.getElementById("gumb-generator").addEventListener(
    "click",
    generirajKombinacije
);

ucitajPodatke();
