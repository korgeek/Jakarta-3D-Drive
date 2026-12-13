"""Supplement studio data with source URLs and independent mesh bounds."""
import json,csv
from pathlib import Path
refs=[
['https://www.toyota.astra.co.id/product/kijang-innova-zenix','https://autocatalogarchive.com/wp-content/uploads/2022/11/Toyota-Innova-Zenix-2023-ID.pdf','https://www.otoplus-online.com/post/toyota-kijang-innova-zenix-sempurna-tunggu-dulu-simak-hasil-test-drive-kami'],
['https://www.toyota.astra.co.id/product/vellfire-hev','https://www.toyotaintercom.com/assets/brosur/Leaflet_All_New_Alphard_Vellfire_-_24-04-2024_compressed1.pdf'],
['https://www.toyota.astra.co.id/sites/default/files/2023-08/brochures/LEAFLET%20ALPHARD%202023_compressed.pdf','https://www.toyota.astra.co.id/product/alphard-hev'],
['https://www.toyota.astra.co.id/corporate-information/news-promo/read/pahami-dimensi-toyota-avanza-untuk-kenyamanan-berkendara','https://info.bluebirdgroup.com/product/taxi-service?lang=id'],
['https://www.toyota.astra.co.id/product/kijang-innova','https://www.toyota.astra.co.id/sites/default/files/2022-02/brochures/catalog%20Venturer%20230222.pdf'],
['https://www.honda-indonesia.com/brochures/35/download'],
['https://www.astramotor-honda.com/vario-160/','https://ik.imagekit.io/zlt25mb52fx/ahmcdn/uploads/download/fa-e-brochure-vario-160-9-16-mock-up-01-lowres-18062025-015136.pdf'],
['https://kartaview.org/details/2352686/234'],
['https://toyotamobile.id/wp-content/uploads/2023/02/Catalog-Veloz.pdf','https://tirto.id/spesifikasi-dan-harga-all-new-veloz-2022-terbaru-di-indonesia-glw3'],
['https://www.toyota.astra.co.id/sites/default/files/2024-09/brochures/Catalog%20-%20New%20Fortuner%20GR%20Sport_compressed_0.pdf']]
def update():
 p=Path('data/vehicles.json');a=json.load(p.open())
 measurements={r['model']:r for r in csv.DictReader(open('reports/measurements.csv'))}
 for r in a:
  k=int(r['index']);r['reference_urls']=refs[k]
  r['measured_geometry']=measurements.get(r['model'])
  r['source_confidence']='project brief plus public specification' if k<2 else 'class estimate' if k==7 else 'published family dimensions, trim not fully verified'
  r['estimated_fields']=['front and rear overhang split','track','sill and glazing','lamps','bumpers','interior','wheel design']
  if k==0:r['estimated_fields']+=['rear proportions partly from G trim image']
  if k==7:r['estimated_fields']+=['all dimensions','destination sign','livery']
  if k==6:r['estimated_fields']+=['single tyre size on both wheels','rider']
 p.write_text(json.dumps(a,ensure_ascii=False,indent=1))
if __name__=='__main__':update()
