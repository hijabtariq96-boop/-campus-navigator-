# Smart Campus Navigator - Emerson University Multan

Files: index.html, style.css, script.js, campus_data.json, navigator.cpp, images/

## GitHub par upload
1. Poora folder (images ke saath) repository mein upload karein.
2. Settings > Pages > Branch: main, folder: / (root) > Save.
3. Kuch minute baad link khul jayega.

Note: file ke naam bilkul waise hi rahen (chhote huroof). Images folder ka naam `images` ho.

## Map ke coordinates
campus_data.json mein har record mein `"lat": null, "lng": null` hai. OpenStreetMap ya Google Maps par jagah par right-click karke coordinates copy karein aur wahan likh dein. Marker khud lag jayega.

## C++ program
g++ navigator.cpp -o navigator && ./navigator   (campus_data.json isi folder mein ho)
